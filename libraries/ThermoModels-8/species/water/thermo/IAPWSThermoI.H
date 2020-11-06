/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2020 OpenFOAM Foundation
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

// * * * * * * * * * * * * * Private Member Functions  * * * * * * * * * * * //

template<class EquationOfState>
inline Foam::IAPWSThermo<EquationOfState>::IAPWSThermo
(
    const EquationOfState& st,
    const scalar Cp,
    const scalar Hf,
    const scalar Tref,
    const scalar Href
)
:
    EquationOfState(st),
    Cp_(Cp),
    Hf_(Hf),
    Tref_(Tref),
    Hsref_(Href)
{}


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class EquationOfState>
inline Foam::IAPWSThermo<EquationOfState>::IAPWSThermo
(
    const word& name,
    const IAPWSThermo& ct
)
:
    EquationOfState(name, ct),
    Cp_(ct.Cp_),
    Hf_(ct.Hf_),
    Tref_(ct.Tref_),
    Hsref_(ct.Hsref_)
{}


template<class EquationOfState>
inline Foam::autoPtr<Foam::IAPWSThermo<EquationOfState>>
Foam::IAPWSThermo<EquationOfState>::clone() const
{
    return autoPtr<IAPWSThermo<EquationOfState>>
    (
        new IAPWSThermo<EquationOfState>(*this)
    );
}


template<class EquationOfState>
inline Foam::autoPtr<Foam::IAPWSThermo<EquationOfState>>
Foam::IAPWSThermo<EquationOfState>::New(const dictionary& dict)
{
    return autoPtr<IAPWSThermo<EquationOfState>>
    (
        new IAPWSThermo<EquationOfState>(dict)
    );
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::limit
(
    const scalar T
) const
{
    return T;
}


template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::Cp
(
    const scalar p,
    const scalar T
) const
{
    return EquationOfState::Cp(p, T);
}


template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::Hs
(
    const scalar p,
    const scalar T
) const
{
    return EquationOfState::H(p, T);
}


template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::Hf() const
{
    return 0;
}


template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::Ha
(
    const scalar p,
    const scalar T
) const
{
    return Hs(p, T) + Hf();
}


template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::S
(
    const scalar p,
    const scalar T
) const
{
    return EquationOfState::S(p, T);
}


template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::Gstd
(
    const scalar T
) const
{
    return 0;
}


template<class EquationOfState>
inline Foam::scalar Foam::IAPWSThermo<EquationOfState>::dCpdT
(
    const scalar p,
    const scalar T
) const
{
    return 0;
}


// * * * * * * * * * * * * * * * Member Operators  * * * * * * * * * * * * * //

template<class EquationOfState>
inline void Foam::IAPWSThermo<EquationOfState>::operator+=
(
    const IAPWSThermo<EquationOfState>& ct
)
{
    scalar Y1 = this->Y();

    EquationOfState::operator+=(ct);

    if (mag(this->Y()) > small)
    {
        Y1 /= this->Y();
        scalar Y2 = ct.Y()/this->Y();
    }
}


// * * * * * * * * * * * * * * * Friend Operators  * * * * * * * * * * * * * //

template<class EquationOfState>
inline Foam::IAPWSThermo<EquationOfState> Foam::operator+
(
    const IAPWSThermo<EquationOfState>& ct1,
    const IAPWSThermo<EquationOfState>& ct2
)
{
    EquationOfState eofs
    (
        static_cast<const EquationOfState&>(ct1)
      + static_cast<const EquationOfState&>(ct2)
    );

    if (mag(eofs.Y()) < small)
    {
        return IAPWSThermo<EquationOfState>
        (
            eofs
        );
    }
    else
    {
        return IAPWSThermo<EquationOfState>
        (
            eofs
        );
    }
}


template<class EquationOfState>
inline Foam::IAPWSThermo<EquationOfState> Foam::operator*
(
    const scalar s,
    const IAPWSThermo<EquationOfState>& ct
)
{
    return IAPWSThermo<EquationOfState>
    (
        s*static_cast<const EquationOfState&>(ct)
    );
}


template<class EquationOfState>
inline Foam::IAPWSThermo<EquationOfState> Foam::operator==
(
    const IAPWSThermo<EquationOfState>& ct1,
    const IAPWSThermo<EquationOfState>& ct2
)
{
    EquationOfState eofs
    (
        static_cast<const EquationOfState&>(ct1)
     == static_cast<const EquationOfState&>(ct2)
    );

    return IAPWSThermo<EquationOfState>
    (
        eofs
    );
}


// ************************************************************************* //
