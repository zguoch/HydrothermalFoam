/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2018 OpenFOAM Foundation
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

\*---------------------------------------------------------------------------*/

#include "htHydroThermo.H"
#include "IAPWS-IF97.H"
// * * * * * * * * * * * * * Private Member Functions  * * * * * * * * * * * //
//TODO: optimize EOS calculation, set freesteam or seawater state (p,T) in the calculate function directly
template<class BasicPsiThermo, class MixtureType>
void Foam::htHydroThermo<BasicPsiThermo, MixtureType>::calculate()
{
    scalarField& hCells = this->he();
    const scalarField& pCells = this->p_;
    // ==============porous media properties====================
    const typename MixtureType::thermoType& mixture_tmp = 
                    this->cellMixture(0);
    this->rho_rock_=mixture_tmp.rho_rock();
    this->cp_rock_=mixture_tmp.cp_rock();
    this->porosity_=mixture_tmp.porosity();
    this->kr_=mixture_tmp.kr();  //thermal conductivity of rock
    // =========================================================

    scalarField& TCells = this->T_.primitiveFieldRef();
    // scalarField& psiCells = this->psi_.primitiveFieldRef();
    const scalarField massCells = this->mass_;
    scalarField& rhoCells = this->rho_.primitiveFieldRef();
    scalarField& rho_lCells = this->rho_l_.primitiveFieldRef();
    scalarField& rho_vCells = this->rho_v_.primitiveFieldRef();
    scalarField& enthalpyCells = this->enthalpy_.primitiveFieldRef();
    scalarField& enthalpy_lCells = this->enthalpy_l_.primitiveFieldRef();
    scalarField& enthalpy_vCells = this->enthalpy_v_.primitiveFieldRef();
    scalarField& S_lCells = this->S_l_.primitiveFieldRef();
    scalarField& alphaPCells = this->alphaP_.primitiveFieldRef();
    scalarField& betaTCells = this->betaT_.primitiveFieldRef();
    scalarField& muCells = this->mu_.primitiveFieldRef();
    scalarField& mu_lCells = this->mu_l_.primitiveFieldRef();
    scalarField& mu_vCells = this->mu_v_.primitiveFieldRef();

    if(this->he().name()=="T")//Energy equation in terms of temperature, don't need to calculate T here
    {
        forAll(TCells, celli)
        {
            const typename MixtureType::thermoType& mixture_ =
                this->cellMixture(celli);

            // In order to be compatible with saltwater EOS or others, here use auto type, it could be SteamState, swEOS, ...
            // TODO: using typename later, because auto would not be too safe.
            auto S = mixture_.get_State_pT(pCells[celli], TCells[celli]);
            rhoCells[celli] = mixture_.rho(S);
            alphaPCells[celli] = mixture_.alphaP(S);
            betaTCells[celli] = mixture_.betaT(S);
            muCells[celli] = mixture_.mu(S);
            enthalpyCells[celli] = mixture_.enthalpy(S);
        }
    }else
    {
        forAll(TCells, celli)
        {
            const typename MixtureType::thermoType& mixture_ =
                this->cellMixture(celli);
            TCells[celli] = mixture_.ThermoEquilibrium
            (
                hCells[celli],
                S_lCells[celli],
                pCells[celli],
                TCells[celli],
                massCells[celli]
            );
            // auto S = mixture_.get_State_pT(pCells[celli], TCells[celli]);
            auto S = mixture_.get_State_ph(pCells[celli], hCells[celli]);
            rhoCells[celli] = mixture_.rho(S);
            rho_lCells[celli] = mixture_.rho_l(S);
            rho_vCells[celli] = mixture_.rho_v(S);
            enthalpyCells[celli] = mixture_.enthalpy(S);
            enthalpy_lCells[celli] = mixture_.enthalpy_l(S);
            enthalpy_vCells[celli] = mixture_.enthalpy_v(S);
            alphaPCells[celli] = mixture_.alphaP(S);
            betaTCells[celli] = mixture_.betaT(S);

            muCells[celli] = mixture_.mu(S);
            mu_lCells[celli] = mixture_.mu_l(S);
            mu_vCells[celli] = mixture_.mu_v(S);
            // Info<<"p: "<<pCells[celli]<<" T: "<<TCells[celli]<<" h: "<<hCells[celli]
            //     <<"\n\tS_l: "<<S_lCells[celli]<<" rho_l: "<<rho_lCells[celli]<<" rho_v: "<<rho_vCells[celli]<<endl;
        }
    }
    volScalarField::Boundary& pBf =
        this->p_.boundaryFieldRef();

    volScalarField::Boundary& TBf =
        this->T_.boundaryFieldRef();

    volScalarField::Boundary& massBf =
        this->mass_.boundaryFieldRef();

    volScalarField::Boundary& rhoBf =
        this->rho_.boundaryFieldRef();

    volScalarField::Boundary& rho_lBf =
        this->rho_l_.boundaryFieldRef();
    volScalarField::Boundary& rho_vBf =
        this->rho_v_.boundaryFieldRef();

    volScalarField::Boundary& enthalpyBf =
        this->enthalpy_.boundaryFieldRef();

    volScalarField::Boundary& enthalpy_lBf =
        this->enthalpy_l_.boundaryFieldRef();
    volScalarField::Boundary& enthalpy_vBf =
        this->enthalpy_v_.boundaryFieldRef();

    volScalarField::Boundary& S_lBf =
        this->S_l_.boundaryFieldRef();
    
    volScalarField::Boundary& alphaPBf =
        this->alphaP_.boundaryFieldRef();

    volScalarField::Boundary& betaTBf =
        this->betaT_.boundaryFieldRef();

    volScalarField::Boundary& heBf =
        this->he().boundaryFieldRef();

    volScalarField::Boundary& muBf =
        this->mu_.boundaryFieldRef();

    volScalarField::Boundary& mu_lBf =
        this->mu_l_.boundaryFieldRef();

    volScalarField::Boundary& mu_vBf =
        this->mu_v_.boundaryFieldRef();

    if(this->he().name()=="T")
    {
        forAll(this->T_.boundaryField(), patchi)
        {
            fvPatchScalarField& pp = pBf[patchi];
            fvPatchScalarField& pT = TBf[patchi];
            fvPatchScalarField& prho = rhoBf[patchi];
            fvPatchScalarField& palphaP = alphaPBf[patchi];
            fvPatchScalarField& pbetaT = betaTBf[patchi];
            fvPatchScalarField& pmu = muBf[patchi];
            fvPatchScalarField& penthalpy = enthalpyBf[patchi];
            forAll(pT, facei)
            {
                const typename MixtureType::thermoType& mixture_ =
                    this->patchFaceMixture(patchi, facei);
                auto S=mixture_.get_State_pT(pp[facei], pT[facei]);
                prho[facei] = mixture_.rho(S);
                palphaP[facei] = mixture_.alphaP(S);
                pbetaT[facei] = mixture_.betaT(S);
                pmu[facei] = mixture_.mu(S);
                penthalpy[facei] = mixture_.enthalpy(S);
            }
        }
    }else
    {
        forAll(this->T_.boundaryField(), patchi)
        {
            fvPatchScalarField& pp = pBf[patchi];
            fvPatchScalarField& pT = TBf[patchi];
            fvPatchScalarField& pmass = massBf[patchi];
            fvPatchScalarField& prho = rhoBf[patchi];
            fvPatchScalarField& prho_l = rho_lBf[patchi];
            fvPatchScalarField& prho_v = rho_vBf[patchi];
            fvPatchScalarField& penthalpy = enthalpyBf[patchi];
            fvPatchScalarField& penthalpy_l = enthalpy_lBf[patchi];
            fvPatchScalarField& penthalpy_v = enthalpy_vBf[patchi];
            fvPatchScalarField& pS_l = S_lBf[patchi];
            fvPatchScalarField& palphaP = alphaPBf[patchi];
            fvPatchScalarField& pbetaT = betaTBf[patchi];
            fvPatchScalarField& phe = heBf[patchi];
            fvPatchScalarField& pmu = muBf[patchi];
            fvPatchScalarField& pmu_l = mu_lBf[patchi];
            fvPatchScalarField& pmu_v = mu_vBf[patchi];
            // fvPatchScalarField& palpha = alphaBf[patchi];

            if (pT.fixesValue())
            {
                forAll(pT, facei)
                {
                    const typename MixtureType::thermoType& mixture_ =
                        this->patchFaceMixture(patchi, facei);

                    // phe[facei] = mixture_.HE(pp[facei], pT[facei]); //TODO: don't need to update

                    // auto S=mixture_.get_State_pT(pp[facei], pT[facei]);
                    auto S = mixture_.get_State_ph(pp[facei], phe[facei]);

                    prho[facei] = mixture_.rho(S);
                    prho_l[facei] = mixture_.rho_l(S);
                    prho_v[facei] = mixture_.rho_v(S);
                    penthalpy[facei] = mixture_.enthalpy(S);
                    penthalpy_l[facei] = mixture_.enthalpy_l(S);
                    penthalpy_v[facei] = mixture_.enthalpy_v(S);
                    palphaP[facei] = mixture_.alphaP(S);
                    pbetaT[facei] = mixture_.betaT(S);
                    pmu[facei] = mixture_.mu(S);
                    pmu_l[facei] = mixture_.mu_l(S);
                    pmu_v[facei] = mixture_.mu_v(S);
                    // liquid saturation
                    if(S.region==4)
                    {
                        // pS_l[facei] = 1; //TODO: fixed later
                        pS_l[facei] = prho_v[facei]*(penthalpy_v[facei] - penthalpy[facei])/( penthalpy[facei]*(prho_l[facei]-prho_v[facei]) - (penthalpy_l[facei]*prho_l[facei]-penthalpy_v[facei]*prho_v[facei]) );
                    }else if(S.region==2)
                    {
                        pS_l[facei] = 0; //TODO: fixed later
                    }
                    else
                    {
                        pS_l[facei] = 1; //TODO: fixed later
                    }
                }
            }
            else
            {
                forAll(pT, facei)
                {
                    const typename MixtureType::thermoType& mixture_ =
                        this->patchFaceMixture(patchi, facei);

                    // TODO: need to fix, call ThermalEquilibrium function
                    // pT[facei] = mixture_.THE(phe[facei], pp[facei], pT[facei]);
                    pT[facei] = mixture_.ThermoEquilibrium
                    (
                        phe[facei],
                        pS_l[facei],
                        pp[facei],
                        pT[facei],
                        pmass[facei]
                    );
                    auto S = mixture_.get_State_ph(pp[facei], phe[facei]);
                    // auto S=mixture_.get_State_pT(pp[facei], pT[facei]);

                    prho[facei] = mixture_.rho(S);
                    prho_l[facei] = mixture_.rho_l(S);
                    prho_v[facei] = mixture_.rho_v(S);
                    penthalpy[facei] = mixture_.enthalpy(S);
                    penthalpy_l[facei] = mixture_.enthalpy_l(S);
                    penthalpy_v[facei] = mixture_.enthalpy_v(S);
                    palphaP[facei] = mixture_.alphaP(S);
                    pbetaT[facei] = mixture_.betaT(S);
                    pmu[facei] = mixture_.mu(S);
                    pmu_l[facei] = mixture_.mu_l(S);
                    pmu_v[facei] = mixture_.mu_v(S);
                    // liquid saturation
                    if(S.region==4)
                    {
                        // pS_l[facei] = 1; //TODO: fixed later
                        pS_l[facei] = prho_v[facei]*(penthalpy_v[facei] - penthalpy[facei])/( penthalpy[facei]*(prho_l[facei]-prho_v[facei]) - (penthalpy_l[facei]*prho_l[facei]-penthalpy_v[facei]*prho_v[facei]) );
                    }else if(S.region==2)
                    {
                        pS_l[facei] = 0; //TODO: fixed later
                    }
                    else
                    {
                        pS_l[facei] = 1; //TODO: fixed later
                    }
                }
            }
        }
    }
}


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class BasicPsiThermo, class MixtureType>
Foam::htHydroThermo<BasicPsiThermo, MixtureType>::htHydroThermo
(
    const fvMesh& mesh,
    const word& phaseName
)
:
    heHydroThermo<BasicPsiThermo, MixtureType>(mesh, phaseName)
{
    calculate();
}


// * * * * * * * * * * * * * * * * Destructor  * * * * * * * * * * * * * * * //

template<class BasicPsiThermo, class MixtureType>
Foam::htHydroThermo<BasicPsiThermo, MixtureType>::~htHydroThermo()
{}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class BasicPsiThermo, class MixtureType>
void Foam::htHydroThermo<BasicPsiThermo, MixtureType>::correct()
{
    if (debug)
    {
        InfoInFunction << endl;
    }
    // check whether the h_ and mass_ need initialization before calling calculate() function
    const bool initialized_h_mass = this->getInitialized_h_mass();
    if(!initialized_h_mass)
    {
        const scalarField& pCells = this->p_;
        const scalarField& TCells = this->T_.primitiveFieldRef();
        scalarField& heCells = this->he();
        scalarField& massCells = this->mass_.primitiveFieldRef();
        // because the boundary conditions have been already initialized in heHydroThermo.C->init(),
        // here only update internal values
        forAll(pCells, celli)
        {
            const typename MixtureType::thermoType& mixture_ = this->cellMixture(celli);
            auto S = mixture_.get_State_pT(pCells[celli], TCells[celli]);

            heCells[celli] = mixture_.enthalpy(S);
            massCells[celli] = mixture_.rho(S);
        }
        this->m_initialized_h_mass_ = true; //set flat to true after initializing
        Info<<"The specific enthalpy and mass of fluid have been updated according to initial T and p"<<endl;
    }

    calculate();

    if (debug)
    {
        Info<< "    Finished" << endl;
    }
}


// ************************************************************************* //
