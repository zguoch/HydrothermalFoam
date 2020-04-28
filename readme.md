[![Generic badge](https://img.shields.io/badge/Doc-Documentation-<COLOR>.svg)](https://gmdpapers.gitlab.io/hydrothermalfoam/)
[![Generic badge](https://img.shields.io/badge/Doc-Manual-<COLOR>.svg)](https://gmdpapers.gitlab.io/hydrothermalfoam/manual/en)
[![Generic badge](https://img.shields.io/badge/Doc-使用手册-<COLOR>.svg)](https://gmdpapers.gitlab.io/hydrothermalfoam/manual/zh)
[![pipelinestate](https://gitlab.com/hydrothermal-openfoam/hydrothermalfoam/badges/master/pipeline.svg)](https://gitlab.com/gmdpapers/hydrothermalfoam/pipelines)
[![GPLv3 License](https://img.shields.io/badge/License-GPL%20v3-yellow.svg)](LICENSE)
 

# Build

**build solvers**
1. `cd solvers`
2. `./Allwmake`

**build libraries**
1. `cd libraries`
2. `./Allmake`


## Solvers

* HydrothermalSinglePhaseDarcyFoam

## libraries
### BoundaryConditions
* HydrothermalHeatFlux
* HydrothermalMassFluxPressure
* SubmarinePressure
* noFlux

### Thermophysical Models
* water

example of **thermophysicalProperties** file

```c++
thermoType
{
    type            htHydroThermo;
    mixture         pureMixture;
    transport       IAPWS;
    thermo          IAPWS;
    equationOfState IAPWS;
    specie          specie;
    energy          temperature;
}

mixture
{
    specie
    {
        molWeight       18;
    }
}
```

* simple

```c++
thermoType
{
    type            htHydroThermo;
    mixture         pureMixture;
    transport       const;
    thermo          const;
    equationOfState Boussinesq;
    specie          specie;
    energy          temperature; //sensibleEnthalpy, temperature
}

mixture
{
    specie
    {
        molWeight       18;
    }
    equationOfState
    {
        rho0            1000;
        T0              273.15;
        beta            0.001;
    }
    thermodynamics
    {
        Cp          5100;
    }
    transport
    {
        mu          0.0001;
    }
}
```

# Debug
The crash problem are mostly due to complex number, e.g. using `sqrt` to calculate squart root of a negative value. negative value to `log`, etc.