/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C) 2011-2016 OpenFOAM Foundation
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

#include "HydrothermalHeatFluxFvPatchScalarField.H"
#include "addToRunTimeSelectionTable.H"
#include "linear.H"
// #include "fvPatchFieldMapper.H"

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::HydrothermalHeatFlux::HydrothermalHeatFlux
(
    const fvPatch& p,
    const DimensionedField<scalar, volMesh>& iF
)
    :
    fixedGradientFvPatchScalarField(p, iF),
    krName_("kr"),
    q_(p.size(), 0.0),
    shape("fixed"),
    qmax(0),
    qmin(0),
    x0(0),
    z0(0),
    c(1)
{}

Foam::HydrothermalHeatFlux::HydrothermalHeatFlux
(
    const HydrothermalHeatFlux& ptf,
    const fvPatch& p,
    const DimensionedField<scalar, volMesh>& iF,
    const fvPatchFieldMapper& mapper
)
    :
    fixedGradientFvPatchScalarField(ptf, p, iF, mapper),
    krName_(ptf.krName_),
    q_(ptf.q_), //why q_(ptf.q_, mapper) is used in turbulentHeatFluxTemperatureFvPatchScalarField.C ?
    shape(ptf.shape),
    qmax(ptf.qmax),
    qmin(ptf.qmin),
    x0(ptf.x0),
    z0(ptf.z0),
    c(ptf.c)
{}

Foam::HydrothermalHeatFlux::HydrothermalHeatFlux
(
    const fvPatch& p,
    const DimensionedField<scalar, volMesh>& iF,
    const dictionary& dict
)
    :
    fixedGradientFvPatchScalarField(p, iF),
    krName_(dict.lookupOrDefault<word>("kr", "kr")),
    q_("q", dict, p.size()),
    shape(dict.lookupOrDefault<word>("shape", "fixed")),
    qmax(dict.lookupOrDefault<scalar>("qmax", 0)),
    qmin(dict.lookupOrDefault<scalar>("qmin", 0)),
    x0(dict.lookupOrDefault<scalar>("x0", 0)),
    z0(dict.lookupOrDefault<scalar>("z0", 0)),
    c(dict.lookupOrDefault<scalar>("c", 1))
{
    fvPatchField<scalar>::operator=(patchInternalField());
    gradient() = 0.0;
}

Foam::HydrothermalHeatFlux::HydrothermalHeatFlux
(
    const HydrothermalHeatFlux& ptf
)
    :
    fixedGradientFvPatchScalarField(ptf),
    krName_(ptf.krName_),
    q_(ptf.q_),
    shape(ptf.shape),
    qmax(ptf.qmax),
    qmin(ptf.qmin),
    x0(ptf.x0),
    z0(ptf.z0),
    c(ptf.c)
{}

Foam::HydrothermalHeatFlux::HydrothermalHeatFlux
(
    const HydrothermalHeatFlux& ptf,
    const DimensionedField<scalar, volMesh>& iF
)
    :
    fixedGradientFvPatchScalarField(ptf, iF),
    krName_(ptf.krName_),
    q_(ptf.q_),
    shape(ptf.shape),
    qmax(ptf.qmax),
    qmin(ptf.qmin),
    x0(ptf.x0),
    z0(ptf.z0),
    c(ptf.c)
{}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

void Foam::HydrothermalHeatFlux::updateCoeffs()
{
    if (updated())
    {
        return;
    }

    const IOdictionary& transportProperties = db().lookupObject<IOdictionary>("transportProperties");
    // const scalar kr(readScalar(transportProperties.lookup("kr")));
    dimensionedScalar kr(transportProperties.lookup(krName_));
    gradient() = q_/kr.value();
    // 1. gaussian shape
    if(shape=="gaussian2d")
    {
        scalarField x(this->patch().Cf().component(0)); 
        gradient()=(qmin + (qmax-qmin)*exp(-((x-x0)*(x-x0))/(2*c*c)))/kr.value(); 
    }else if(shape=="gaussian3d")
    {
        scalarField x(this->patch().Cf().component(0)); 
        scalarField y(this->patch().Cf().component(2)); 
        gradient()=(qmin + (qmax-qmin)*exp(-((x-x0)*(x-x0) + (y-z0)*(y-z0))/(2*c*c)))/kr.value(); 
    }
    fixedGradientFvPatchScalarField::updateCoeffs();
}

void Foam::HydrothermalHeatFlux::write(Ostream& os) const
{
    fixedGradientFvPatchScalarField::write(os);
    writeEntry(os, "q", q_);
    writeEntryIfDifferent<word>(os, "kr","kr",krName_);
    writeEntry(os, "value", *this);
}

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
makePatchTypeField
(
    fvPatchScalarField,
    HydrothermalHeatFlux
);
}

// ************************************************************************* //