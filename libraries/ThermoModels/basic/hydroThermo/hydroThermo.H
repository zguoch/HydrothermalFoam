/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2019 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

Class
    Foam::hydroThermo

Description
    Basic thermodynamic properties based on density

SourceFiles
    hydroThermo.C

\*---------------------------------------------------------------------------*/

#ifndef hydroThermo_H
#define hydroThermo_H

#include "fluidThermo.H"
#include "runTimeSelectionTables.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                       Class hydroThermo Declaration
\*---------------------------------------------------------------------------*/

class hydroThermo
:
    public fluidThermo
{

protected:

    // Protected data
        // Flag: whether h and mass_ have been initialized
        // they are initialzied in heHydroThermo.C->init(), but if the pressure is initialized as static solution
        // the specific enthalpy and mass of fluid must be initialized again according to initial pressure and temperature,
        // otherwise it will be failed in ThermalEquilibrium process
        bool m_initialized_h_mass_;
        //- Porous media properties
        dimensionedScalar rho_rock_; //rock density
        dimensionedScalar cp_rock_; //rock specific heat
        dimensionedScalar porosity_; //porosity
        dimensionedScalar kr_; //thermal conductivity of rock

        //- Density field [kg/m^3]
        //  Named 'hydroThermo' to avoid (potential) conflict with solver density
        volScalarField mass_;    //advective mass [kg/m^3]
        volScalarField rho_;    //bulk density [kg/m^3]
        volScalarField rho_l_; //liquid density [kg/m^3]
        volScalarField rho_v_; //vapour density [kg/m^3]

        volScalarField enthalpy_;    //bulk specific enthalpy [J/kg]
        volScalarField enthalpy_l_; //liquid specific enthalpy [J/kg]
        volScalarField enthalpy_v_; //vapour specific enthalpy [J/kg]

        volScalarField S_l_; //liquid saturation which is solved in ThermalEquilibrium function

        // Return thermal expansivity [1/T==1/K], alphaP=(drho/dT/rho) constant p, 
        // see Eqn. 5 of Hasenclever et al.(2014)(doi:10.1038/nature13174)
        volScalarField alphaP_;

        // Return thermal compressibility [1/p==(ms^2)/kg], betaT=(drho/dP/rho) constant T, 
        // see Eqn. 5 of Hasenclever et al.(2014)(doi:10.1038/nature13174)
        volScalarField betaT_;

        //- Compressibility [s^2/m^2]
        volScalarField psi_;

        //- Dynamic viscosity [kg/m/s]
        volScalarField mu_;
        volScalarField mu_l_;
        volScalarField mu_v_;

    // Protected Member Functions

        //- Construct as copy (not implemented)
        hydroThermo(const hydroThermo&);


public:

    //- Runtime type information
    TypeName("hydroThermo");


    //- Declare run-time constructor selection table
    declareRunTimeSelectionTable
    (
        autoPtr,
        hydroThermo,
        fvMesh,
        (const fvMesh& mesh, const word& phaseName),
        (mesh, phaseName)
    );


    // Constructors

        //- Construct from mesh and phase name
        hydroThermo
        (
            const fvMesh&,
            const word& phaseName
        );

        //- Construct from mesh, dictionary and phase name
        hydroThermo
        (
            const fvMesh&,
            const dictionary&,
            const word& phaseName
        );


    //- Selector
    static autoPtr<hydroThermo> New
    (
        const fvMesh&,
        const word& phaseName=word::null
    );


    //- Destructor
    virtual ~hydroThermo();


    // Member Functions

        // Fields derived from thermodynamic state variables
            // init properties
            // virtual tmp<volScalarField> init_properties() const;
            
            //- Density [kg/m^3]
            virtual tmp<volScalarField> rho() const;
            //- Density for patch [kg/m^3]
            virtual tmp<scalarField> rho(const label patchi) const;
            //- Return non-const access to the local density field [kg/m^3]
            virtual volScalarField& rho();

            //- Advective mass [kg/m^3]
            virtual tmp<volScalarField> mass() const;
            //- Density for patch [kg/m^3]
            virtual tmp<scalarField> mass(const label patchi) const;
            //- Return non-const access to the local density field [kg/m^3]
            virtual volScalarField& mass();

            //- Liquid density [kg/m^3]
            virtual tmp<volScalarField> rho_l() const;
            //- Liquid density for patch [kg/m^3]
            virtual tmp<scalarField> rho_l(const label patchi) const;
            //- Return non-const access to the local liquid density field [kg/m^3]
            virtual volScalarField& rho_l();

            //- Vapour density [kg/m^3]
            virtual tmp<volScalarField> rho_v() const;
            //- Vapour density for patch [kg/m^3]
            virtual tmp<scalarField> rho_v(const label patchi) const;
            //- Return non-const access to the local vapour density field [kg/m^3]
            virtual volScalarField& rho_v();

            //- Specific enthalpy [J/kg]
            virtual tmp<volScalarField> enthalpy() const;
            //- Specific enthalpy for patch [J/kg]
            virtual tmp<scalarField> enthalpy(const label patchi) const;
            //- Return non-const access to the local specific enthalpy field [J/kg]
            virtual volScalarField& enthalpy();

            //- Specific enthalpy [J/kg]
            virtual tmp<volScalarField> enthalpy_l() const;
            //- Specific enthalpy for patch [J/kg]
            virtual tmp<scalarField> enthalpy_l(const label patchi) const;
            //- Return non-const access to the local specific enthalpy field [J/kg]
            virtual volScalarField& enthalpy_l();

            //- Specific enthalpy [J/kg]
            virtual tmp<volScalarField> S_l() const;
            //- Specific enthalpy for patch [J/kg]
            virtual tmp<scalarField> S_l(const label patchi) const;
            //- Return non-const access to the local specific enthalpy field [J/kg]
            virtual volScalarField& S_l();

            //- Specific enthalpy [J/kg]
            virtual tmp<volScalarField> enthalpy_v() const;
            //- Specific enthalpy for patch [J/kg]
            virtual tmp<scalarField> enthalpy_v(const label patchi) const;
            //- Return non-const access to the local specific enthalpy field [J/kg]
            virtual volScalarField& enthalpy_v();

            //- Add the given density correction to the density field.
            //  Used to update the density field following pressure solution
            virtual void correctRho(const volScalarField& deltaRho);

            virtual tmp<volScalarField> alphaP() const;
            virtual tmp<scalarField> alphaP(const label patchi) const;
            virtual volScalarField& alphaP();

            virtual tmp<volScalarField> betaT() const;
            virtual tmp<scalarField> betaT(const label patchi) const;
            virtual volScalarField& betaT();

            //- Compressibility [s^2/m^2]
            virtual const volScalarField& psi() const;

        // Access to transport state variables

            //- Dynamic viscosity of mixture [kg/m/s]
            virtual tmp<volScalarField> mu() const;
            //- Dynamic viscosity of mixture for patch [kg/m/s]
            virtual tmp<scalarField> mu(const label patchi) const;
            virtual tmp<volScalarField> mu_l() const;
            virtual tmp<scalarField> mu_l(const label patchi) const;
            virtual tmp<volScalarField> mu_v() const;
            virtual tmp<scalarField> mu_v(const label patchi) const;

            //- Porous media properties
            virtual dimensionedScalar rho_rock() const;
            virtual dimensionedScalar cp_rock() const;
            virtual dimensionedScalar porosity() const;
            virtual dimensionedScalar kr() const;
            // virtual void setInitialized_h_mass(bool flag);
            virtual void needInitialize();
            virtual bool getInitialized_h_mass();
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
