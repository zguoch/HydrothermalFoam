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

// * * * * * * * * * * * * * Private Member Functions  * * * * * * * * * * * //

template<class BasicPsiThermo, class MixtureType>
void Foam::htHydroThermo<BasicPsiThermo, MixtureType>::calculate()
{
    const scalarField& hCells = this->he();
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
    scalarField& rhoCells = this->rho_.primitiveFieldRef();
    scalarField& alphaPCells = this->alphaP_.primitiveFieldRef();
    scalarField& betaTCells = this->betaT_.primitiveFieldRef();
    scalarField& muCells = this->mu_.primitiveFieldRef();
    scalarField& enthalpyCells = this->enthalpy_.primitiveFieldRef();
    // scalarField& alphaCells = this->alpha_.primitiveFieldRef();
    if(this->he().name()=="T")//Energy equation in terms of temperature, don't need to calculate T here
    {
        forAll(TCells, celli)
        {
            const typename MixtureType::thermoType& mixture_ =
                this->cellMixture(celli);
            // auto& mixture_ = this->cellMixtureModifiable(celli);//using the new member function of the new defined mixture (hydrothermalMixture) class

            // TCells[celli] = mixture_.THE
            // (
            //     hCells[celli],
            //     pCells[celli],
            //     TCells[celli]
            // );

            // mixture_.setState_pT(pCells[celli], TCells[celli]);//accroding to p and T, set state firstly
            // psiCells[celli] = mixture_.psi(pCells[celli], TCells[celli]);
            rhoCells[celli] = mixture_.rho(pCells[celli], TCells[celli]);
            alphaPCells[celli] = mixture_.alphaP(pCells[celli], TCells[celli]);
            betaTCells[celli] = mixture_.betaT(pCells[celli], TCells[celli]);

            muCells[celli] = mixture_.mu(pCells[celli], TCells[celli]);
            enthalpyCells[celli] = mixture_.enthalpy(pCells[celli], TCells[celli]);
            // alphaCells[celli] = mixture_.alphah(pCells[celli], TCells[celli]);
        }
    }else
    {
        forAll(TCells, celli)
        {
            const typename MixtureType::thermoType& mixture_ =
                this->cellMixture(celli);

            TCells[celli] = mixture_.THE
            (
                hCells[celli],
                pCells[celli],
                TCells[celli]
            );

            // psiCells[celli] = mixture_.psi(pCells[celli], TCells[celli]);
            rhoCells[celli] = mixture_.rho(pCells[celli], TCells[celli]);
            alphaPCells[celli] = mixture_.alphaP(pCells[celli], TCells[celli]);
            betaTCells[celli] = mixture_.betaT(pCells[celli], TCells[celli]);

            muCells[celli] = mixture_.mu(pCells[celli], TCells[celli]);
            enthalpyCells[celli] = mixture_.enthalpy(pCells[celli], TCells[celli]);
            // alphaCells[celli] = mixture_.alphah(pCells[celli], TCells[celli]);
        }
    }
    
    volScalarField::Boundary& pBf =
        this->p_.boundaryFieldRef();

    volScalarField::Boundary& TBf =
        this->T_.boundaryFieldRef();

    // volScalarField::Boundary& psiBf =
    //     this->psi_.boundaryFieldRef();
    volScalarField::Boundary& enthalpyBf =
        this->enthalpy_.boundaryFieldRef();

    volScalarField::Boundary& rhoBf =
        this->rho_.boundaryFieldRef();
    
    volScalarField::Boundary& alphaPBf =
        this->alphaP_.boundaryFieldRef();

    volScalarField::Boundary& betaTBf =
        this->betaT_.boundaryFieldRef();

    volScalarField::Boundary& heBf =
        this->he().boundaryFieldRef();

    volScalarField::Boundary& muBf =
        this->mu_.boundaryFieldRef();

    // volScalarField::Boundary& alphaBf =
    //     this->alpha_.boundaryFieldRef();

    if(this->he().name()=="T")
    {
        forAll(this->T_.boundaryField(), patchi)
        {
            fvPatchScalarField& pp = pBf[patchi];
            fvPatchScalarField& pT = TBf[patchi];
            // fvPatchScalarField& ppsi = psiBf[patchi];
            fvPatchScalarField& prho = rhoBf[patchi];
            fvPatchScalarField& palphaP = alphaPBf[patchi];
            fvPatchScalarField& pbetaT = betaTBf[patchi];
            fvPatchScalarField& phe = heBf[patchi];
            fvPatchScalarField& pmu = muBf[patchi];
            fvPatchScalarField& penthalpy = enthalpyBf[patchi];
            // fvPatchScalarField& palpha = alphaBf[patchi];

            if (pT.fixesValue())
            {
                forAll(pT, facei)
                {
                    const typename MixtureType::thermoType& mixture_ =
                        this->patchFaceMixture(patchi, facei);

                    phe[facei] = mixture_.HE(pp[facei], pT[facei]);

                    // ppsi[facei] = mixture_.psi(pp[facei], pT[facei]);
                    prho[facei] = mixture_.rho(pp[facei], pT[facei]);
                    palphaP[facei] = mixture_.alphaP(pp[facei], pT[facei]);
                    pbetaT[facei] = mixture_.betaT(pp[facei], pT[facei]);
                    pmu[facei] = mixture_.mu(pp[facei], pT[facei]);
                    penthalpy[facei] = mixture_.enthalpy(pp[facei], pT[facei]);
                    // palpha[facei] = mixture_.alphah(pp[facei], pT[facei]);
                }
            }
            else
            {
                forAll(pT, facei)
                {
                    const typename MixtureType::thermoType& mixture_ =
                        this->patchFaceMixture(patchi, facei);

                    // pT[facei] = mixture_.THE(phe[facei], pp[facei], pT[facei]);

                    // ppsi[facei] = mixture_.psi(pp[facei], pT[facei]);
                    prho[facei] = mixture_.rho(pp[facei], pT[facei]);
                    palphaP[facei] = mixture_.alphaP(pp[facei], pT[facei]);
                    pbetaT[facei] = mixture_.betaT(pp[facei], pT[facei]);
                    pmu[facei] = mixture_.mu(pp[facei], pT[facei]);
                    penthalpy[facei] = mixture_.enthalpy(pp[facei], pT[facei]);
                    // palpha[facei] = mixture_.alphah(pp[facei], pT[facei]);
                }
            }
        }
    }else
    {
        forAll(this->T_.boundaryField(), patchi)
        {
            fvPatchScalarField& pp = pBf[patchi];
            fvPatchScalarField& pT = TBf[patchi];
            // fvPatchScalarField& ppsi = psiBf[patchi];
            fvPatchScalarField& prho = rhoBf[patchi];
            fvPatchScalarField& palphaP = alphaPBf[patchi];
            fvPatchScalarField& pbetaT = betaTBf[patchi];
            fvPatchScalarField& phe = heBf[patchi];
            fvPatchScalarField& pmu = muBf[patchi];
            fvPatchScalarField& penthalpy = enthalpyBf[patchi];
            // fvPatchScalarField& palpha = alphaBf[patchi];

            if (pT.fixesValue())
            {
                forAll(pT, facei)
                {
                    const typename MixtureType::thermoType& mixture_ =
                        this->patchFaceMixture(patchi, facei);

                    phe[facei] = mixture_.HE(pp[facei], pT[facei]);

                    // ppsi[facei] = mixture_.psi(pp[facei], pT[facei]);
                    prho[facei] = mixture_.rho(pp[facei], pT[facei]);
                    palphaP[facei] = mixture_.alphaP(pp[facei], pT[facei]);
                    pbetaT[facei] = mixture_.betaT(pp[facei], pT[facei]);
                    pmu[facei] = mixture_.mu(pp[facei], pT[facei]);
                    penthalpy[facei] = mixture_.enthalpy(pp[facei], pT[facei]);
                    // palpha[facei] = mixture_.alphah(pp[facei], pT[facei]);
                }
            }
            else
            {
                forAll(pT, facei)
                {
                    const typename MixtureType::thermoType& mixture_ =
                        this->patchFaceMixture(patchi, facei);

                    pT[facei] = mixture_.THE(phe[facei], pp[facei], pT[facei]);

                    // ppsi[facei] = mixture_.psi(pp[facei], pT[facei]);
                    prho[facei] = mixture_.rho(pp[facei], pT[facei]);
                    palphaP[facei] = mixture_.alphaP(pp[facei], pT[facei]);
                    pbetaT[facei] = mixture_.betaT(pp[facei], pT[facei]);
                    pmu[facei] = mixture_.mu(pp[facei], pT[facei]);
                    penthalpy[facei] = mixture_.enthalpy(pp[facei], pT[facei]);
                    // palpha[facei] = mixture_.alphah(pp[facei], pT[facei]);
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

    calculate();

    if (debug)
    {
        Info<< "    Finished" << endl;
    }
}


// ************************************************************************* //
