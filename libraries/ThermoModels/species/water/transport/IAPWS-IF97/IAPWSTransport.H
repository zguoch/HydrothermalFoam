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

Class
    Foam::IAPWSTransport

Description
    Constant properties Transport package.
    Templated into a given thermodynamics package (needed for thermal
    conductivity).

SourceFiles
    IAPWSTransportI.H
    IAPWSTransport.C

\*---------------------------------------------------------------------------*/

#ifndef IAPWSTransport_H
#define IAPWSTransport_H
#include "IAPWS-IF97.H"
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// Forward declaration of friend functions and operators

template<class Thermo> class IAPWSTransport;

template<class Thermo>
inline IAPWSTransport<Thermo> operator+
(
    const IAPWSTransport<Thermo>&,
    const IAPWSTransport<Thermo>&
);

template<class Thermo>
inline IAPWSTransport<Thermo> operator*
(
    const scalar,
    const IAPWSTransport<Thermo>&
);

template<class Thermo>
Ostream& operator<<
(
    Ostream&,
    const IAPWSTransport<Thermo>&
);


/*---------------------------------------------------------------------------*\
                           Class IAPWSTransport Declaration
\*---------------------------------------------------------------------------*/

template<class Thermo>
class IAPWSTransport
:
    public Thermo
{
    // Private Data

    //- Thermal expansion coefficient
    scalar beta_;
    // Private Member Functions

        //- Construct from components
        inline IAPWSTransport
        (
            const Thermo& t
        );


public:

    // Constructors

        //- Construct as named copy
        inline IAPWSTransport(const word&, const IAPWSTransport&);

        //- Construct from dictionary
        IAPWSTransport(const dictionary& dict);

        //- Construct and return a clone
        inline autoPtr<IAPWSTransport> clone() const;

        // Selector from dictionary
        inline static autoPtr<IAPWSTransport> New(const dictionary& dict);


    // Member Functions

        //- Return the instantiated type name
        static word typeName()
        {
            return "IAPWS<" + Thermo::typeName() + '>';
        }
        

        //- Dynamic viscosity [kg/m/s]
        inline scalar mu(const scalar p, const scalar T) const;
        inline scalar mu_l(const scalar p, const scalar T) const;
        inline scalar mu_v(const scalar p, const scalar T) const;

        inline scalar mu(SteamState S) const;
        inline scalar mu_l(SteamState S) const;
        inline scalar mu_v(SteamState S) const;

        //- Thermal conductivity [W/m/K]
        inline scalar kappa(const scalar p, const scalar T) const;

        //- Thermal diffusivity of enthalpy [kg/m/s]
        inline scalar alphah(const scalar p, const scalar T) const;

        // Species diffusivity
        // inline scalar D(const scalar p, const scalar T) const;

        //- Write to Ostream
        void write(Ostream& os) const;


    // Member Operators

        inline void operator+=(const IAPWSTransport&);
        inline void operator*=(const scalar);


    // Friend operators

        friend IAPWSTransport operator+ <Thermo>
        (
            const IAPWSTransport&,
            const IAPWSTransport&
        );

        friend IAPWSTransport operator* <Thermo>
        (
            const scalar,
            const IAPWSTransport&
        );


    // Ostream Operator

        friend Ostream& operator<< <Thermo>
        (
            Ostream&,
            const IAPWSTransport&
        );
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "IAPWSTransportI.H"

#ifdef NoRepository
    #include "IAPWSTransport.C"
#endif

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
