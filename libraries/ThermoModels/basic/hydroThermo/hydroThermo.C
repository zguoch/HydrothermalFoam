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

#include "hydroThermo.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
    defineTypeNameAndDebug(hydroThermo, 0);
    defineRunTimeSelectionTable(hydroThermo, fvMesh);
}


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::hydroThermo::hydroThermo(const fvMesh& mesh, const word& phaseName)
:
    fluidThermo(mesh, phaseName),
    rho_
    (
        IOobject
        (
            phasePropertyName("thermo:rho"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),

    alphaP_
    (
        IOobject
        (
            phasePropertyName("thermo:alphaP"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,0,0,-1,0,0,0)
    ),

    betaT_
    (
        IOobject
        (
            phasePropertyName("thermo:betaT"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(-1,1,2,0,0,0,0)
    ),

    psi_
    (
        IOobject
        (
            phasePropertyName("thermo:psi"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0, -2, 2, 0, 0)
    ),

    mu_
    (
        IOobject
        (
            phasePropertyName("thermo:mu"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(1, -1, -1, 0, 0)
    )
{}


Foam::hydroThermo::hydroThermo
(
    const fvMesh& mesh,
    const dictionary& dict,
    const word& phaseName
)
:
    fluidThermo(mesh, dict, phaseName),
    rho_
    (
        IOobject
        (
            phasePropertyName("thermo:rho"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),

    alphaP_
    (
        IOobject
        (
            phasePropertyName("thermo:alphaP"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,0,0,-1,0,0,0)
    ),

    betaT_
    (
        IOobject
        (
            phasePropertyName("thermo:kappaT"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(-1,1,2,0,0,0,0)
    ),

    psi_
    (
        IOobject
        (
            phasePropertyName("thermo:psi"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0, -2, 2, 0, 0)
    ),

    mu_
    (
        IOobject
        (
            phasePropertyName("thermo:mu"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(1, -1, -1, 0, 0)
    )
{}


// * * * * * * * * * * * * * * * * Selectors * * * * * * * * * * * * * * * * //

Foam::autoPtr<Foam::hydroThermo> Foam::hydroThermo::New
(
    const fvMesh& mesh,
    const word& phaseName
)
{
    return basicThermo::New<hydroThermo>(mesh, phaseName);
}


// * * * * * * * * * * * * * * * * Destructor  * * * * * * * * * * * * * * * //

Foam::hydroThermo::~hydroThermo()
{}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::rho() const
{
    return rho_;
}


Foam::tmp<Foam::scalarField> Foam::hydroThermo::rho(const label patchi) const
{
    return rho_.boundaryField()[patchi];
}


Foam::volScalarField& Foam::hydroThermo::rho()
{
    return rho_;
}


void Foam::hydroThermo::correctRho(const Foam::volScalarField& deltaRho)
{
    rho_ += deltaRho;
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::alphaP() const
{
    return alphaP_;
}


Foam::tmp<Foam::scalarField> Foam::hydroThermo::alphaP(const label patchi) const
{
    return alphaP_.boundaryField()[patchi];
}


Foam::volScalarField& Foam::hydroThermo::alphaP()
{
    return alphaP_;
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::betaT() const
{
    return betaT_;
}


Foam::tmp<Foam::scalarField> Foam::hydroThermo::betaT(const label patchi) const
{
    return betaT_.boundaryField()[patchi];
}


Foam::volScalarField& Foam::hydroThermo::betaT()
{
    return betaT_;
}

const Foam::volScalarField& Foam::hydroThermo::psi() const
{
    return psi_;
}


Foam::tmp<Foam::volScalarField> Foam::hydroThermo::mu() const
{
    return mu_;
}


Foam::tmp<Foam::scalarField> Foam::hydroThermo::mu(const label patchi) const
{
    return mu_.boundaryField()[patchi];
}


// ************************************************************************* //
