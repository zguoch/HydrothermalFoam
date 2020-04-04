autoPtr<hydroThermo> pThermo(hydroThermo::New(mesh));
hydroThermo& thermo = pThermo();
// new defined thermophysical model: htHydroThermo, supporting temperature and enthalpy for energy equation
thermo.validate(args.executable(), "h","T"); 

// pressure
volScalarField& p=thermo.p();

// Temperature field
volScalarField& T=thermo.T();

// Darcy Velocity
volVectorField U
(
    IOobject
    (
        "U",
        runTime.timeName(),
        mesh,
        IOobject::READ_IF_PRESENT,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedVector("U",dimensionSet(0,1,-1,0,0,0,0),vector::zero)
);

// Permeability
volScalarField permeability
(
    IOobject
    (
        "permeability",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
    
// read rock properties
#include <readTransportProperties.H>

// Fluid density
volScalarField rho
(
    IOobject
    (
        "rho",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    thermo.rho()
);
    
// fluid dynamic viscosity
volScalarField mu
(
    IOobject
    (
        "mu",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    thermo.mu()
);

//  specific heat of fluid
volScalarField Cp
(
    IOobject
    (
        "Cp",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    thermo.Cp()
);

//  thermal expansivity
volScalarField alphaP
(
    IOobject
    (
        "alphaP",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    thermo.alphaP()
);

//  compresibility
volScalarField betaT
(
    IOobject
    (
        "betaT",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    thermo.betaT()
);

#include "readGravitationalAcceleration.H"

#include "compressibleCreatePhi.H"


