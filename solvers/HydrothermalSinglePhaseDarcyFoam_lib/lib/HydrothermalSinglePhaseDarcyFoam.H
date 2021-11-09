/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C) 2011-2016 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------*/
 
/**
 * @file HydrothermalSinglePhaseDarcyFoam.C
 * @brief The main program of HydrothermalSinglePhaseDarcyFoam solver.
 * 
 * which is developed to modeling **porous flow** and **heat transfer** for solving 
 * hydrothermal circulation problem (e.g. [Hasenclever et al., 2014](https://doi.org/10.1038/nature13174)).
 * 
 * \dotfile HydrothermalSinglePhaseDarcyFoam.dot
 * @author Zhikui Guo (zguo@geomar.de)
 * @version 1.0 
 * @date 2019-10-14
 * @copyright Copyright (c) 2020 by [Zhikui Guo](https://www.modernfig.cn) and [Lars Rüpke](https://www.geomar.de/index.php?id=lruepke)
 * 
 */

// #include "fvCFD.H"
// #include "pimpleControl.H" 
// #include "simpleMatrix.H"  //for investigating coefficients matrix
// // new defined thermophysical model: hydroThermo, htHydroThermo, see libraries
// #include "hydroThermo.H"
// #include <mpi.h>
#include "argList.H"
#include "Time.H"
//---------------------------------------------
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //
#ifndef TEST_RUN
#define TEST_RUN

class cAspectFoam
{
public:
  const Foam::argList* m_args;
  Foam::Time* m_runTime;
public:
  cAspectFoam(const Foam::argList* args);
  ~cAspectFoam();
  int test_run();
};






#endif
// ************************************************************************* //
