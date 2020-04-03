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
    Foam::hydrothermalConstThermo

Description
    Constant properties thermodynamics package
    templated into the EquationOfState.

SourceFiles
    hydrothermalConstThermoI.H
    hydrothermalConstThermo.C

\*---------------------------------------------------------------------------*/

#ifndef hydrothermalConstThermo_H
#define hydrothermalConstThermo_H

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// Forward declaration of friend functions and operators

template<class EquationOfState> class hydrothermalConstThermo;

template<class EquationOfState>
inline hydrothermalConstThermo<EquationOfState> operator+
(
    const hydrothermalConstThermo<EquationOfState>&,
    const hydrothermalConstThermo<EquationOfState>&
);

template<class EquationOfState>
inline hydrothermalConstThermo<EquationOfState> operator*
(
    const scalar,
    const hydrothermalConstThermo<EquationOfState>&
);

template<class EquationOfState>
inline hydrothermalConstThermo<EquationOfState> operator==
(
    const hydrothermalConstThermo<EquationOfState>&,
    const hydrothermalConstThermo<EquationOfState>&
);

template<class EquationOfState>
Ostream& operator<<
(
    Ostream&,
    const hydrothermalConstThermo<EquationOfState>&
);


/*---------------------------------------------------------------------------*\
                           Class hydrothermalConstThermo Declaration
\*---------------------------------------------------------------------------*/

template<class EquationOfState>
class hydrothermalConstThermo
:
    public EquationOfState
{
    // Private Data

        scalar Cp_;
        // scalar Hf_;


    // Private Member Functions

        //- Construct from components
        inline hydrothermalConstThermo
        (
            const EquationOfState& st,
            const scalar cp
        );


public:

    // Constructors

        //- Construct from dictionary
        hydrothermalConstThermo(const dictionary& dict);

        //- Construct as named copy
        inline hydrothermalConstThermo(const word&, const hydrothermalConstThermo&);

        //- Construct and return a clone
        inline autoPtr<hydrothermalConstThermo> clone() const;

        //- Selector from dictionary
        inline static autoPtr<hydrothermalConstThermo> New(const dictionary& dict);


    // Member Functions

        //- Return the instantiated type name
        static word typeName()
        {
            return "const<" + EquationOfState::typeName() + '>';
        }

        //- Limit the temperature to be in the range Tlow_ to Thigh_
        inline scalar limit(const scalar T) const;


        // Fundamental properties

            //- Heat capacity at constant pressure [J/kg/K]
            inline scalar Cp(const scalar p, const scalar T) const;

            //- Absolute Enthalpy [J/kg]
            inline scalar Ha(const scalar p, const scalar T) const;

            //- Sensible enthalpy [J/kg]
            inline scalar Hs(const scalar p, const scalar T) const;

            //- Chemical enthalpy [J/kg]
            inline scalar Hc() const;

            //- Entropy [J/kg/K]
            inline scalar S(const scalar p, const scalar T) const;

            #include "HtoEthermo.H"


        // Derivative term used for Jacobian

            //- Derivative of Gibbs free energy w.r.t. temperature
            inline scalar dGdT(const scalar p, const scalar T) const;

            //- Temperature derivative of heat capacity at constant pressure
            inline scalar dCpdT(const scalar p, const scalar T) const;


        // I-O

            //- Write to Ostream
            void write(Ostream& os) const;


    // Member Operators

        inline void operator+=(const hydrothermalConstThermo&);


    // Friend operators

        friend hydrothermalConstThermo operator+ <EquationOfState>
        (
            const hydrothermalConstThermo&,
            const hydrothermalConstThermo&
        );

        friend hydrothermalConstThermo operator* <EquationOfState>
        (
            const scalar,
            const hydrothermalConstThermo&
        );

        friend hydrothermalConstThermo operator== <EquationOfState>
        (
            const hydrothermalConstThermo&,
            const hydrothermalConstThermo&
        );


    // IOstream Operators

        friend Ostream& operator<< <EquationOfState>
        (
            Ostream&,
            const hydrothermalConstThermo&
        );
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "hydrothermalConstThermoI.H"

#ifdef NoRepository
    #include "hydrothermalConstThermo.C"
#endif

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
