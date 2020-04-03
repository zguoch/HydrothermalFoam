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

\*---------------------------------------------------------------------------*/

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Thermo>
inline Foam::hydrothermalConstTransport<Thermo>::hydrothermalConstTransport
(
    const Thermo& t,
    const scalar mu
)
:
    Thermo(t),
    mu_(mu)
{}


template<class Thermo>
inline Foam::hydrothermalConstTransport<Thermo>::hydrothermalConstTransport
(
    const word& name,
    const hydrothermalConstTransport& ct
)
:
    Thermo(name, ct),
    mu_(ct.mu_)
{}


template<class Thermo>
inline Foam::autoPtr<Foam::hydrothermalConstTransport<Thermo>>
Foam::hydrothermalConstTransport<Thermo>::clone() const
{
    return autoPtr<hydrothermalConstTransport<Thermo>>
    (
        new hydrothermalConstTransport<Thermo>(*this)
    );
}


template<class Thermo>
inline Foam::autoPtr<Foam::hydrothermalConstTransport<Thermo>>
Foam::hydrothermalConstTransport<Thermo>::New
(
    const dictionary& dict
)
{
    return autoPtr<hydrothermalConstTransport<Thermo>>
    (
        new hydrothermalConstTransport<Thermo>(dict)
    );
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Thermo>
inline Foam::scalar Foam::hydrothermalConstTransport<Thermo>::mu
(
    const scalar p,
    const scalar T
) const
{
    return mu_;
}


template<class Thermo>
inline Foam::scalar Foam::hydrothermalConstTransport<Thermo>::kappa
(
    const scalar p,
    const scalar T
) const
{
    return 0;
    // return this->Cp(p, T)*mu(p, T)*rPr_;
}


template<class Thermo>
inline Foam::scalar Foam::hydrothermalConstTransport<Thermo>::alphah
(
    const scalar p,
    const scalar T
) const
{
    return 0;
    // return mu(p, T)*rPr_;
}


// * * * * * * * * * * * * * * * Member Operators  * * * * * * * * * * * * * //

template<class Thermo>
inline void Foam::hydrothermalConstTransport<Thermo>::operator+=
(
    const hydrothermalConstTransport<Thermo>& st
)
{
    scalar Y1 = this->Y();

    Thermo::operator+=(st);

    if (mag(this->Y()) > small)
    {
        Y1 /= this->Y();
        scalar Y2 = st.Y()/this->Y();

        mu_ = Y1*mu_ + Y2*st.mu_;
    }
}


template<class Thermo>
inline void Foam::hydrothermalConstTransport<Thermo>::operator*=
(
    const scalar s
)
{
    Thermo::operator*=(s);
}


// * * * * * * * * * * * * * * * Friend Operators  * * * * * * * * * * * * * //

template<class Thermo>
inline Foam::hydrothermalConstTransport<Thermo> Foam::operator+
(
    const hydrothermalConstTransport<Thermo>& ct1,
    const hydrothermalConstTransport<Thermo>& ct2
)
{
    Thermo t
    (
        static_cast<const Thermo&>(ct1) + static_cast<const Thermo&>(ct2)
    );

    if (mag(t.Y()) < small)
    {
        return hydrothermalConstTransport<Thermo>
        (
            t,
            0
        );
    }
    else
    {
        scalar Y1 = ct1.Y()/t.Y();
        scalar Y2 = ct2.Y()/t.Y();

        return hydrothermalConstTransport<Thermo>
        (
            t,
            Y1*ct1.mu_ + Y2*ct2.mu_
        );
    }
}


template<class Thermo>
inline Foam::hydrothermalConstTransport<Thermo> Foam::operator*
(
    const scalar s,
    const hydrothermalConstTransport<Thermo>& ct
)
{
    return hydrothermalConstTransport<Thermo>
    (
        s*static_cast<const Thermo&>(ct),
        ct.mu_
    );
}


// ************************************************************************* //
