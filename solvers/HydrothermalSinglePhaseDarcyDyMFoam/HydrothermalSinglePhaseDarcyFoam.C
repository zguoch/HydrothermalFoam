/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C) 2011-2016 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------*/
 
/**
 * @file HydrothermalSinglePhaseDarcyFoam.C
 * @brief The main program of HydrothermalSinglePhaseDarcyFoam solver.
 * 
 * which is developed to modeling **porous flow** and **heat transfer** for solving 
 * hydrothermal circulation problem (e.g. [Hasenclever et al., 2014](https://doi.org/10.1038/nature13174)).
 * 
 * \dotfile HydrothermalSinglePhaseDarcyFoam.dot
 * @author Zhikui Guo (zguo@geomar.de)
 * @version 1.0 
 * @date 2019-10-14
 * @copyright Copyright (c) 2020 by [Zhikui Guo](https://www.modernfig.cn) and [Lars Rüpke](https://www.geomar.de/index.php?id=lruepke)
 * 
 */

#include "fvCFD.H"
#include "dynamicFvMesh.H"
#include "pimpleControl.H" 
#include "pressureControl.H"
#include "CorrectPhi.H"
#include "localEulerDdtScheme.H"
#include "fvcSmooth.H"
// new defined thermophysical model: hydroThermo, htHydroThermo, see libraries
#include "hydroThermo.H"
//---------------------------------------------
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //


int main(int argc, char *argv[])
{
    #include "postProcess.H"

    #include "setRootCaseLists.H"
    #include "createTime.H"
    #include "createDynamicFvMesh.H"
    #include "createDyMControls.H"
    #include "createFields.H"
    #include "initContinuityErrs.H"
    #include "createRhoUfIfPresent.H"
    // initialize pressure: correct initial hydrostatic pressure is very important!!!
    if(runTime.timeName()=="0")
    {
        Info<<"Initialize hydrostatic pressure"<<endl;
        #include "initpEqn.H"
        #include "updateProps.H"
        #include "initpEqn.H"
        // #include "updateProps.H"
        Info<<"Initialize hydrostatic pressure end"<<endl;
    }
    // Get some constant values
    const scalar endTime( readScalar(runTime.controlDict().lookup("endTime")));
    const scalar sec_year = 86400*365;

    while (runTime.run())
    {
        // #include "readTimeControls.H"
        #include "readDyMControls.H"
        #include "compressibleCourantNo.H"
        #include "setDeltaT.H"

        // Store divrhoU from the previous mesh so that it can be mapped
        // and used in correctPhi to ensure the corrected phi has the
        // same divergence
        autoPtr<volScalarField> divrhoU;
        if (correctPhi)
        {
            divrhoU = new volScalarField
            (
                "divrhoU",
                fvc::div(fvc::absolute(phi, rho, U))
            );
        }
        
        runTime++;

        while (pimple.loop())
        {
            if (pimple.firstPimpleIter() || moveMeshOuterCorrectors)
            {
                Info<<"存储动量设置rhoUf"<<endl;
                // Store momentum to set rhoUf for introduced faces.
                autoPtr<volVectorField> rhoU;
                if (rhoUf.valid())
                {
                    rhoU.reset(new volVectorField("rhoU", rho*U));
                }

                Info<<"更新网格"<<endl;
                mesh.update();
                if (mesh.changing())
                {
                    Info<<"更新MRF"<<endl;
                    MRF.update();
                    Info<<"修正phi"<<endl;
                    if (correctPhi)
                    {
                        // Calculate absolute flux
                        // from the mapped surface velocity
                        phi = mesh.Sf() & rhoUf();

                        #include "correctPhi_local.H"
                        Info<<"flux relatieve操作"<<endl;
                        // Make the fluxes relative to the mesh-motion
                        fvc::makeRelative(phi, rho, U);
                    }

                    if (checkMeshCourantNo)
                    {
                        #include "meshCourantNo.H"
                    }
                }
            }
            Info<<"求解能量方程"<<endl;
            #include "EEqn.H"
            MRF.correctBoundaryVelocity(U);
            Info<<"求解压力方程"<<endl;
            #include "pEqn.H"
        }
        
        Info<<"更新属性"<<endl;
        #include "updateProps.H"
        
        // ---------------------------------------

        runTime.write();
        
        #include "reportTotalExecutionTime.H"
    }

    Info<< "End\n" << endl;

    return 0;
}


// ************************************************************************* //
