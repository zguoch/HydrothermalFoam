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
    m_initialized_h_mass_(true),
    rho_rock_(dimensionedScalar("thermo:rho_rock", dimDensity,0)),
    cp_rock_(dimensionedScalar("thermo:cp_rock", dimensionSet(0, 2, -2, -1, 0, 0, 0),0)),
    porosity_(dimensionedScalar("thermo:porosity", dimensionSet(0, 0, 0, 0, 0, 0, 0),0)),
    kr_(dimensionedScalar("thermo:kr", dimensionSet(1, 1, -3, -1, 0, 0, 0),0)),
    mass_
    (
        IOobject
        (
            phasePropertyName("thermo:mass"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),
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

    rho_l_
    (
        IOobject
        (
            phasePropertyName("thermo:rho_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),

    rho_v_
    (
        IOobject
        (
            phasePropertyName("thermo:rho_v"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),

    enthalpy_
    (
        IOobject
        (
            phasePropertyName("thermo:enthalpy"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,2,-2,0,0,0,0)
    ),

    enthalpy_l_
    (
        IOobject
        (
            phasePropertyName("thermo:enthalpy_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,2,-2,0,0,0,0)
    ),

    enthalpy_v_
    (
        IOobject
        (
            phasePropertyName("thermo:enthalpy_v"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,2,-2,0,0,0,0)
    ),

    S_l_
    (
        IOobject
        (
            phasePropertyName("thermo:S_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,0,0,0,0,0,0)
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
    ),

    mu_l_
    (
        IOobject
        (
            phasePropertyName("thermo:mu_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(1, -1, -1, 0, 0)
    ),

    mu_v_
    (
        IOobject
        (
            phasePropertyName("thermo:mu_v"),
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
    m_initialized_h_mass_(true),
    rho_rock_(dimensionedScalar("thermo:rho_rock", dimDensity,0)),
    cp_rock_(dimensionedScalar("thermo:cp_rock", dimensionSet(0, 2, -2, -1, 0, 0, 0),0)),
    porosity_(dimensionedScalar("thermo:porosity", dimensionSet(0, 0, 0, 0, 0, 0, 0),0)),
    kr_(dimensionedScalar("thermo:kr", dimensionSet(1, 1, -3, -1, 0, 0, 0),0)),
    mass_
    (
        IOobject
        (
            phasePropertyName("thermo:mass"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),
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

    rho_l_
    (
        IOobject
        (
            phasePropertyName("thermo:rho_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),

    rho_v_
    (
        IOobject
        (
            phasePropertyName("thermo:rho_v"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimDensity
    ),

    enthalpy_
    (
        IOobject
        (
            phasePropertyName("thermo:enthalpy"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,2,-2,0,0,0,0)
    ),

    enthalpy_l_
    (
        IOobject
        (
            phasePropertyName("thermo:enthalpy_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,2,-2,0,0,0,0)
    ),

    enthalpy_v_
    (
        IOobject
        (
            phasePropertyName("thermo:enthalpy_v"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,2,-2,0,0,0,0)
    ),

    S_l_
    (
        IOobject
        (
            phasePropertyName("thermo:S_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(0,0,0,0,0,0,0)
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
    ),

    mu_l_
    (
        IOobject
        (
            phasePropertyName("thermo:mu_l"),
            mesh.time().timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionSet(1, -1, -1, 0, 0)
    ),

    mu_v_
    (
        IOobject
        (
            phasePropertyName("thermo:mu_v"),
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
Foam::tmp<Foam::volScalarField> Foam::hydroThermo::mass() const
{
    return mass_;
}
Foam::tmp<Foam::scalarField> Foam::hydroThermo::mass(const label patchi) const
{
    return mass_.boundaryField()[patchi];
}
Foam::volScalarField& Foam::hydroThermo::mass()
{
    return mass_;
}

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

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::rho_l() const
{
    return rho_l_;
}
Foam::tmp<Foam::scalarField> Foam::hydroThermo::rho_l(const label patchi) const
{
    return rho_l_.boundaryField()[patchi];
}
Foam::volScalarField& Foam::hydroThermo::rho_l()
{
    return rho_l_;
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::rho_v() const
{
    return rho_v_;
}
Foam::tmp<Foam::scalarField> Foam::hydroThermo::rho_v(const label patchi) const
{
    return rho_v_.boundaryField()[patchi];
}
Foam::volScalarField& Foam::hydroThermo::rho_v()
{
    return rho_v_;
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::enthalpy() const
{
    return enthalpy_;
}
Foam::tmp<Foam::scalarField> Foam::hydroThermo::enthalpy(const label patchi) const
{
    return enthalpy_.boundaryField()[patchi];
}
Foam::volScalarField& Foam::hydroThermo::enthalpy()
{
    return enthalpy_;
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::enthalpy_l() const
{
    return enthalpy_l_;
}
Foam::tmp<Foam::scalarField> Foam::hydroThermo::enthalpy_l(const label patchi) const
{
    return enthalpy_l_.boundaryField()[patchi];
}
Foam::volScalarField& Foam::hydroThermo::enthalpy_l()
{
    return enthalpy_l_;
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::enthalpy_v() const
{
    return enthalpy_v_;
}
Foam::tmp<Foam::scalarField> Foam::hydroThermo::enthalpy_v(const label patchi) const
{
    return enthalpy_v_.boundaryField()[patchi];
}
Foam::volScalarField& Foam::hydroThermo::enthalpy_v()
{
    return enthalpy_v_;
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::S_l() const
{
    return S_l_;
}
Foam::tmp<Foam::scalarField> Foam::hydroThermo::S_l(const label patchi) const
{
    return S_l_.boundaryField()[patchi];
}
Foam::volScalarField& Foam::hydroThermo::S_l()
{
    return S_l_;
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

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::mu_l() const
{
    return mu_l_;
}


Foam::tmp<Foam::scalarField> Foam::hydroThermo::mu_l(const label patchi) const
{
    return mu_l_.boundaryField()[patchi];
}

Foam::tmp<Foam::volScalarField> Foam::hydroThermo::mu_v() const
{
    return mu_v_;
}


Foam::tmp<Foam::scalarField> Foam::hydroThermo::mu_v(const label patchi) const
{
    return mu_v_.boundaryField()[patchi];
}

Foam::dimensionedScalar Foam::hydroThermo::rho_rock() const
{
    return rho_rock_;
}

Foam::dimensionedScalar Foam::hydroThermo::cp_rock() const
{
    return cp_rock_;
}

Foam::dimensionedScalar Foam::hydroThermo::porosity() const
{
    return porosity_;
}

Foam::dimensionedScalar Foam::hydroThermo::kr() const
{
    return kr_;
}

// void Foam::hydroThermo::setInitialized_h_mass(bool flag)
// {
//     m_initialized_h_mass_ = flag;
// }
void Foam::hydroThermo::needInitialize()
{
    m_initialized_h_mass_ = false;
}

bool Foam::hydroThermo::getInitialized_h_mass()
{
    return m_initialized_h_mass_;
}
// ************************************************************************* //
