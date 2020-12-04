/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2015-2018 OpenFOAM Foundation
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

Note: modified from Boussinesq.C
\*---------------------------------------------------------------------------*/

#include "IAPWSEOS.H"
#include "IOstreams.H"

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Specie>
Foam::IAPWSEOS<Specie>::IAPWSEOS
(
    const dictionary& dict
)
:
    Specie(dict),
    rho_rock_(dict.subDict("porousMedia").lookup("rho_rock")),
    cp_rock_(dict.subDict("porousMedia").lookup("cp_rock")),
    porosity_(dict.subDict("porousMedia").lookup("porosity")),
    kr_(dict.subDict("porousMedia").lookup("kr")),
    cutoffT_(dict.lookupOrDefault("cutoffT",1473.15)) //default is 1200 deg.C (magmatic temperature)
{
    rhoCp_r=rho_rock_.value() * cp_rock_.value();
    m_porosity=porosity_.value();
    porosityRhoCp_r=rhoCp_r * (1-m_porosity);
    m_rho_rock=rho_rock_.value();
    m_cp_rock=cp_rock_.value();
    m_cutoffT = cutoffT_.value();
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Specie>
void Foam::IAPWSEOS<Specie>::write(Ostream& os) const
{
    os  << this->name() << endl;
    os  << token::BEGIN_BLOCK << incrIndent << nl;

    Specie::write(os);
    dictionary dict("porousMedia");
    dict.add("rho_rock", rho_rock_);
    dict.add("cp_rock", cp_rock_);
    dict.add("porosity", porosity_);
    dict.add("kr", kr_);
    
    os  << indent << "IAPWS-IF97 EOS"<<" cutoff temperature is "<<m_cutoffT;

    os  << decrIndent << token::END_BLOCK << nl;
}


// * * * * * * * * * * * * * * * Ostream Operator  * * * * * * * * * * * * * //

template<class Specie>
Foam::Ostream& Foam::operator<<
(
    Ostream& os,
    const IAPWSEOS<Specie>& b
)
{
    b.write(os);
    return os;
}


// ************************************************************************* //
