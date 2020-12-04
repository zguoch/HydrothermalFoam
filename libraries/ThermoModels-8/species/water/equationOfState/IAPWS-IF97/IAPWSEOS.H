/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2015-2019 OpenFOAM Foundation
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
    Foam::IAPWSEOS

Description
    Equation of state (EOS) of water and steam from IAPWS-IF97

SourceFiles
    IAPWSEOSI.H
    IAPWSEOS.C
Note: modified from Boussinesq.H
\*---------------------------------------------------------------------------*/

#ifndef IAPWSEOS_H
#define IAPWSEOS_H

#include "autoPtr.H"
#include "IAPWS-IF97.H"
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// Forward declaration of friend functions and operators

template<class Specie> class IAPWSEOS;

template<class Specie>
inline IAPWSEOS<Specie> operator+
(
    const IAPWSEOS<Specie>&,
    const IAPWSEOS<Specie>&
);

template<class Specie>
inline IAPWSEOS<Specie> operator*
(
    const scalar,
    const IAPWSEOS<Specie>&
);

template<class Specie>
inline IAPWSEOS<Specie> operator==
(
    const IAPWSEOS<Specie>&,
    const IAPWSEOS<Specie>&
);

template<class Specie>
Ostream& operator<<
(
    Ostream&,
    const IAPWSEOS<Specie>&
);


/*---------------------------------------------------------------------------*\
                    Class IAPWSEOS Declaration
\*---------------------------------------------------------------------------*/

template<class Specie>
class IAPWSEOS
:
    public Specie
{
    
    //- Porous media properties
    dimensionedScalar rho_rock_; //rock density
    dimensionedScalar cp_rock_; //rock specific heat
    dimensionedScalar porosity_; //porosity
    dimensionedScalar kr_; //thermal conductivity of rock
    dimensionedScalar cutoffT_;
    // value of rock properties
    scalar rhoCp_r,m_porosity, porosityRhoCp_r, m_rho_rock, m_cp_rock, m_cutoffT;
public:

    // Constructors

        //- Construct from components
        inline IAPWSEOS
        (
            const Specie& sp
        );

        //- Construct from dictionary
        IAPWSEOS(const dictionary& dict);

        //- Construct as named copy
        inline IAPWSEOS
        (
            const word& name,
            const IAPWSEOS&
        );

        //- Construct and return a clone
        inline autoPtr<IAPWSEOS> clone() const;

        // Selector from dictionary
        inline static autoPtr<IAPWSEOS> New
        (
            const dictionary& dict
        );


    // Member Functions

        //- Return the instantiated type name
        static word typeName()
        {
            return
                "IAPWS<"
              + word(Specie::typeName_()) + '>';
        }

        //- Porous media properties
        inline dimensionedScalar rho_rock() const;
        inline dimensionedScalar cp_rock() const;
        inline dimensionedScalar porosity() const;
        inline dimensionedScalar kr() const;
        // Fundamental properties

            //- Is the equation of state is incompressible i.e. rho != f(p)
            static const bool incompressible = false;

            //- Is the equation of state is isochoric i.e. rho = const
            static const bool isochoric = false;

            // Private Data
            inline SteamState get_State_ph(scalar p, scalar h) const;
            inline SteamState get_State_pT(scalar p, scalar& T) const;

            //- Return temperature  calculated from p and h
            inline scalar T_ph(scalar p, scalar h) const;
            inline scalar T_ph(SteamState S) const;

            //- Return bulk density [kg/m^3]
            inline scalar rho(scalar p, scalar T) const;
            //- Return liquid density [kg/m^3]
            inline scalar rho_l(scalar p, scalar T) const;
            //- Return vapour density [kg/m^3]
            inline scalar rho_v(scalar p, scalar T) const;

            //- Return bulk density [kg/m^3]
            inline scalar rho(SteamState S) const;
            //- Return liquid density [kg/m^3]
            inline scalar rho_l(SteamState S) const;
            //- Return vapour density [kg/m^3]
            inline scalar rho_v(SteamState S) const;

            //- Return bulk specific enthalpy [J/kg]
            inline scalar enthalpy(scalar p, scalar T) const;
            //- Return liquid specific enthalpy [J/kg]
            inline scalar enthalpy_l(scalar p, scalar T) const;
            //- Return vapour specific enthalpy [J/kg]
            inline scalar enthalpy_v(scalar p, scalar T) const;

            //- Return bulk specific enthalpy [J/kg]
            inline scalar enthalpy(SteamState S) const;
            //- Return liquid specific enthalpy [J/kg]
            inline scalar enthalpy_l(SteamState S) const;
            //- Return vapour specific enthalpy [J/kg]
            inline scalar enthalpy_v(SteamState S) const;

            // Return thermal expansivity [1/T==1/K], alphaP=(drho/dT/rho) constant p, see Eqn. 5 of Hasenclever et al.(2014)(doi:10.1038/nature13174)
            inline scalar alphaP(scalar p, scalar T) const;
            inline scalar alphaP(SteamState S) const;

            // Return thermal compressibility [1/p==(ms^2)/kg], betaT=(drho/dP/rho) constant T, see Eqn. 5 of Hasenclever et al.(2014)(doi:10.1038/nature13174)
            inline scalar betaT(scalar p, scalar T) const;
            inline scalar betaT(SteamState S) const;

            //- Return enthalpy departure [J/kg]
            inline scalar H(const scalar p, const scalar T) const;

            //- Return Cp departure [J/(kg K]
            inline scalar Cp(scalar p, scalar T) const;
            inline scalar Cp(SteamState S) const;

            //- Return internal energy departure [J/kg]
            inline scalar E(const scalar p, const scalar T) const;

            //- Return Cv departure [J/(kg K]
            inline scalar Cv(scalar p, scalar T) const;

            //- Return entropy [J/kg/K]
            inline scalar S(const scalar p, const scalar T) const;

            //- Return compressibility rho/p [s^2/m^2]
            inline scalar psi(scalar p, scalar T) const;

            //- Return compression factor []
            inline scalar Z(scalar p, scalar T) const;

            //- Return (Cp - Cv) [J/(kg K]
            inline scalar CpMCv(scalar p, scalar T) const;

            inline scalar Props_crit_p(
                    const scalar psat, 
                    scalar& T_c, 
                    scalar& h_lc, 
                    scalar& h_vc, 
                    scalar& rho_lc, 
                    scalar& rho_vc) const;
            inline scalar Solve_T(
                    scalar& h, 
                    const scalar H_t,
                    const scalar p, 
                    const scalar T0,
                    const scalar Mass_f,
                    const scalar tol,
                    const scalar iter_max,
                    const scalar Ttest0) const;
            inline scalar Solve_h(
                    scalar& h, 
                    const scalar H_t,
                    const scalar p, 
                    const scalar T0,
                    const scalar Mass_f,
                    const scalar tol,
                    const scalar iter_max,
                    const scalar Ttest0) const;
            inline scalar Solve_T_bisection(
                    scalar& h, 
                    const scalar H_t,
                    const scalar p, 
                    const scalar tol,
                    const scalar iter_max,
                    scalar Tup,
                    scalar Tdown) const;
            inline scalar Solve_h_bisection(
                    scalar& h, 
                    const scalar H_t,
                    const scalar p, 
                    const scalar tol,
                    const scalar iter_max,
                    scalar hup,
                    scalar hdown) const;
            inline scalar H_pT(const scalar p, const scalar T, scalar& h_f, scalar& H_f) const; //give p and T, return H = H_r + H_f
            inline scalar H_ph(const scalar p, const scalar h, scalar& T, scalar& H_f) const; //give p and h, return H = H_r + H_f
            inline scalar ThermoEquilibrium(
                    scalar& h, 
                    scalar& S_l,
                    const scalar p, 
                    const scalar T0,
                    const scalar Mass_f,
                    const scalar tol=1e-8,
                    const scalar iter_max=10) const;
        // IO

            //- Write to Ostream
            void write(Ostream& os) const;


    // Member Operators

        inline void operator=(const IAPWSEOS&);
        inline void operator+=(const IAPWSEOS&);
        inline void operator*=(const scalar);


    // Friend operators

        friend IAPWSEOS operator+ <Specie>
        (
            const IAPWSEOS&,
            const IAPWSEOS&
        );

        friend IAPWSEOS operator* <Specie>
        (
            const scalar s,
            const IAPWSEOS&
        );

        friend IAPWSEOS operator== <Specie>
        (
            const IAPWSEOS&,
            const IAPWSEOS&
        );


    // Ostream Operator

        friend Ostream& operator<< <Specie>
        (
            Ostream&,
            const IAPWSEOS&
        );
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "IAPWSEOSI.H"

#ifdef NoRepository
    #include "IAPWSEOS.C"
#endif

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
