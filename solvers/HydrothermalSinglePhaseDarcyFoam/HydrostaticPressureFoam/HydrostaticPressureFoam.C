/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C) 2011-2016 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------*/
 
/**
 * @file HydrostaticPressureFoam.C
 * @brief The main program of HydrostaticPressureFoam solver.
 * 
 * * Hydrostatic pressure equation: 
 * \f[ \nabla p_{static} =\rho \vec{g} \f]
 * However, there is no implicit implementation of \f$ \nabla (field) \f$, i.e., there is not something like fvm::grad(phi). So we need to change the hydrostatic pressure to make it suitable for solving in OF.
 * 
 * * Let's construct a divergence formula, 
 * \f[ \nabla \cdot (\vec{g}p_{static}) = \vec{g}\cdot \nabla p_{static} + p_{static}\nabla \vec{g} \f]
 * then combing these two equations we can get the final equation for hydrostatic pressure (where \f$ \nabla \vec{g} = 0 \f$),
 * 
 * \f[ \vec{g}\nabla p_{static} = \nabla \cdot (\vec{g}p_{static}) = \rho ||\vec{g}||^2 \f]
 *  this equation can be easily solved in OF. 
 * 
 * @author Zhikui Guo (zguo@geomar.de)
 * @version 1.0 
 * @date 2019-10-14
 * @copyright Copyright (c) 2020 by [Zhikui Guo](https://www.modernfig.cn) and [Lars Rüpke](https://www.geomar.de/index.php?id=lruepke)
 * 
 */

#include "fvCFD.H"
#include "pimpleControl.H" 
#include "simpleMatrix.H"  //for investigating coefficients matrix
// new defined thermophysical model: hydroThermo, htHydroThermo, see libraries
#include "hydroThermo.H"
#include "fvOptions.H"
//---------------------------------------------
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// Keep other things same as HydrothermalSinglePhaseDarcyFoam !!!
int main(int argc, char *argv[])
{
    #include "postProcess.H"

    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMesh.H"
    #include "createControl.H"
    #include "createFields.H"
    // create p_static field and initialize it as p
    volScalarField p_static(IOobject( "p_static", runTime.timeName(), mesh, IOobject::NO_READ, IOobject::AUTO_WRITE), p);
    #include "createTimeControls.H"
    {
        #include "readTimeControls.H"
        volScalarField rAU(permeability/mu); //This is required by noFlux boundary condition of p
        surfaceScalarField rhorAUf("rhorAUf", fvc::interpolate(rho*rAU));//rho/A on surface
        surfaceScalarField phig("phig",(fvc::interpolate(rho)*rhorAUf * g) & mesh.Sf());
        surfaceScalarField phi_g("phi_g", g & mesh.Sf());

        fvScalarMatrix psEqn( fvm::div(phi_g,p_static) == rho*magSqr(g) );
        psEqn.solve();
        volScalarField p_dynamic("p_dynamic", p - p_static);
        p_static.write();
        p_dynamic.write();
    }

    Info<< "End\n" << endl;

    return 0;
}


// ************************************************************************* //
