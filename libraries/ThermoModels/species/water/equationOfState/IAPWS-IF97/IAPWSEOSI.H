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

Note: modified from BoussinesqI.H
\*---------------------------------------------------------------------------*/

#include "IAPWSEOS.H"

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Specie>
inline Foam::IAPWSEOS<Specie>::IAPWSEOS
(
    const Specie& sp
)
:
    Specie(sp)
{}


template<class Specie>
inline Foam::IAPWSEOS<Specie>::IAPWSEOS
(
    const word& name,
    const IAPWSEOS<Specie>& b
)
:
    Specie(name, b)
{}


template<class Specie>
inline Foam::autoPtr<Foam::IAPWSEOS<Specie>>
Foam::IAPWSEOS<Specie>::clone() const
{
    return autoPtr<IAPWSEOS<Specie>>
    (
        new IAPWSEOS<Specie>(*this)
    );
}


template<class Specie>
inline Foam::autoPtr<Foam::IAPWSEOS<Specie>>
Foam::IAPWSEOS<Specie>::New
(
    const dictionary& dict
)
{
    return autoPtr<IAPWSEOS<Specie>>
    (
        new IAPWSEOS<Specie>(dict)
    );
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Specie>
inline Foam::label Foam::IAPWSEOS<Specie>::setState_pT
(
    scalar p,
    scalar T
) 
{
    steamState_=freesteam_set_pT(p,T);
    return 0; 
}

template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::rho
(
    scalar p,
    scalar T
) const
{
    scalar T0=T, p0=p;
    CheckSetLim_pT(p0, T0);
    return freesteam_rho(freesteam_set_pT(p,T)); 
}

template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::alphaP
(
    scalar p,
    scalar T
) const
{
    return alphaP_pT(freesteam_set_pT(p,T)); 
}

template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::betaT
(
    scalar p,
    scalar T
) const
{
    return betaT_pT(freesteam_set_pT(p,T)); 
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::H(scalar p, scalar T) const
{
    return freesteam_h(freesteam_set_pT(p,T));
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::Cp(scalar p, scalar T) const
{
    return freesteam_cp(freesteam_set_pT(p,T));
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::E(scalar p, scalar T) const
{
    return 0;
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::Cv(scalar p, scalar T) const
{
    return freesteam_cv(freesteam_set_pT(p,T)); 
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::S
(
    scalar p,
    scalar T
) const
{
    return freesteam_s(freesteam_set_pT(p,T));
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::psi
(
    scalar p,
    scalar T
) const
{
    return 0;
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::Z
(
    scalar p,
    scalar T
) const
{
    return 0;
}


template<class Specie>
inline Foam::scalar Foam::IAPWSEOS<Specie>::CpMCv
(
    scalar p,
    scalar T
) const
{
    return 0;
}


// * * * * * * * * * * * * * * * Member Operators  * * * * * * * * * * * * * //

template<class Specie>
inline void Foam::IAPWSEOS<Specie>::operator=
(
    const IAPWSEOS<Specie>& b
)
{
    Specie::operator=(b);
}


template<class Specie>
inline void Foam::IAPWSEOS<Specie>::operator+=
(
    const IAPWSEOS<Specie>& b
)
{
    scalar Y1 = this->Y();
    Specie::operator+=(b);

    if (mag(this->Y()) > small)
    {
        Y1 /= this->Y();
        const scalar Y2 = b.Y()/this->Y();
    }
}


template<class Specie>
inline void Foam::IAPWSEOS<Specie>::operator*=(const scalar s)
{
    Specie::operator*=(s);
}


// * * * * * * * * * * * * * * * Friend Operators  * * * * * * * * * * * * * //

template<class Specie>
inline Foam::IAPWSEOS<Specie> Foam::operator+
(
    const IAPWSEOS<Specie>& b1,
    const IAPWSEOS<Specie>& b2
)
{
    Specie sp(static_cast<const Specie&>(b1) + static_cast<const Specie&>(b2));

    if (mag(sp.Y()) < small)
    {
        return IAPWSEOS<Specie>
        (
            sp
        );
    }
    else
    {
        const scalar Y1 = b1.Y()/sp.Y();
        const scalar Y2 = b2.Y()/sp.Y();

        return IAPWSEOS<Specie>
        (
            sp
        );
    }
}


template<class Specie>
inline Foam::IAPWSEOS<Specie> Foam::operator*
(
    const scalar s,
    const IAPWSEOS<Specie>& b
)
{
    return IAPWSEOS<Specie>
    (
        s*static_cast<const Specie&>(b)
    );
}


template<class Specie>
inline Foam::IAPWSEOS<Specie> Foam::operator==
(
    const IAPWSEOS<Specie>& b1,
    const IAPWSEOS<Specie>& b2
)
{
    Specie sp(static_cast<const Specie&>(b1) == static_cast<const Specie&>(b2));

    const scalar Y1 = b1.Y()/sp.Y();
    const scalar Y2 = b2.Y()/sp.Y();

    return IAPWSEOS<Specie>
    (
        sp
    );
}


// ************************************************************************* //
