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
inline Foam::IAPWSTransport<Thermo>::IAPWSTransport
(
    const Thermo& t
)
:
    Thermo(t)
{}


template<class Thermo>
inline Foam::IAPWSTransport<Thermo>::IAPWSTransport
(
    const word& name,
    const IAPWSTransport& ct
)
:
    Thermo(name, ct)
{}


template<class Thermo>
inline Foam::autoPtr<Foam::IAPWSTransport<Thermo>>
Foam::IAPWSTransport<Thermo>::clone() const
{
    return autoPtr<IAPWSTransport<Thermo>>
    (
        new IAPWSTransport<Thermo>(*this)
    );
}


template<class Thermo>
inline Foam::autoPtr<Foam::IAPWSTransport<Thermo>>
Foam::IAPWSTransport<Thermo>::New
(
    const dictionary& dict
)
{
    return autoPtr<IAPWSTransport<Thermo>>
    (
        new IAPWSTransport<Thermo>(dict)
    );
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Thermo>
inline Foam::scalar Foam::IAPWSTransport<Thermo>::mu
(
    const scalar p,
    const scalar T
) const
{
    scalar T0=T, p0=p;
    CheckSetLim_pT(p0, T0);
    return mu_pT(p0,T0); 
}


template<class Thermo>
inline Foam::scalar Foam::IAPWSTransport<Thermo>::kappa
(
    const scalar p,
    const scalar T
) const
{
    return this->Cp(p, T)*mu(p, T);
}


template<class Thermo>
inline Foam::scalar Foam::IAPWSTransport<Thermo>::alphah
(
    const scalar p,
    const scalar T
) const
{
    return mu(p, T);
}


// * * * * * * * * * * * * * * * Member Operators  * * * * * * * * * * * * * //

template<class Thermo>
inline void Foam::IAPWSTransport<Thermo>::operator+=
(
    const IAPWSTransport<Thermo>& st
)
{
    scalar Y1 = this->Y();

    Thermo::operator+=(st);

    if (mag(this->Y()) > small)
    {
        Y1 /= this->Y();
        scalar Y2 = st.Y()/this->Y();
    }
}


template<class Thermo>
inline void Foam::IAPWSTransport<Thermo>::operator*=
(
    const scalar s
)
{
    Thermo::operator*=(s);
}


// * * * * * * * * * * * * * * * Friend Operators  * * * * * * * * * * * * * //

template<class Thermo>
inline Foam::IAPWSTransport<Thermo> Foam::operator+
(
    const IAPWSTransport<Thermo>& ct1,
    const IAPWSTransport<Thermo>& ct2
)
{
    Thermo t
    (
        static_cast<const Thermo&>(ct1) + static_cast<const Thermo&>(ct2)
    );

    if (mag(t.Y()) < small)
    {
        return IAPWSTransport<Thermo>
        (
            t
        );
    }
    else
    {
        scalar Y1 = ct1.Y()/t.Y();
        scalar Y2 = ct2.Y()/t.Y();

        return IAPWSTransport<Thermo>
        (
            t
        );
    }
}


template<class Thermo>
inline Foam::IAPWSTransport<Thermo> Foam::operator*
(
    const scalar s,
    const IAPWSTransport<Thermo>& ct
)
{
    return IAPWSTransport<Thermo>
    (
        s*static_cast<const Thermo&>(ct),
        ct.mu_
    );
}


// ************************************************************************* //
