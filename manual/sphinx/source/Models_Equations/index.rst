.. _models-equations:

**************************
Model description
**************************

.. include:: ../include.rst_


Solver and equations
=======================

The solver is named :code:`HydrothermalSinglePhaseDarcyFoam`, 
which is designed to resolve fluid flow within submarine hydrothermal circulation systems.
The hydrothermal fluid flow is governed by Darcy's law (Eqn. :eq:`eq:darcy`), 
mass continuity (Eqn. :eq:`eq:conti`) and energy conservation (Eqn. :eq:`eq:temperature`) equations shown below, 

.. math::
    :label: eq:darcy 

    \vec{U} = - \frac{k}{\mu_f} (\nabla p -\rho \vec{g})
    
.. math::
    :label: eq:conti
    
    \varepsilon \frac{\partial \rho_f}{\partial t} + \nabla \cdot (\vec{U} \rho_f)

.. math::
    :label: eq:pressure
    
    \varepsilon \rho_f \left( \beta_f \frac{\partial p}{\partial t} - \alpha_f \frac{\partial T}{\partial t} \right) = \nabla \cdot \left( \rho_f \frac{k}{\mu_f} (\nabla p - \rho_f \vec{g}) \right)

.. math::
    :label: eq:temperature
    
    (\varepsilon \rho_f C_{pf} + (1-\varepsilon)\rho_r C_{pr})\frac{\partial T}{\partial t} = \nabla \cdot (\lambda_r \nabla T) - \rho_f C_{pf} \vec{U}\cdot \nabla T + \frac{\mu_f}{k} \parallel \vec{U} \parallel ^2 - \left( \frac{\partial ln \rho_f}{\partial ln T} \right)_p \frac{Dp}{Dt}

where the pressure equation :eq:`eq:pressure` is derived from continuity equation :eq:`eq:conti` and Darcy's law :eq:`eq:darcy` (see :cite:`hasenclever2014hybrid`).

.. note::
    see |paper_hydrothermalfoam| for details of symbols and mathmatic model description.

Boundary conditions
=======================

The available boundary conditions (BCs) of temperature and pressure for :code:`HydrothermalSinglePhaseDarcyFoam` are presented below.

.. tip::
    Syntax of all the input files of OpenFOAM, thus of |foam| is C++ style.
    The basic form of a boundary condition can be written as following dictionary structure,

    .. code-block:: cpp

        patchName
        {
            type    boundaryConditionType; //compulsive
            value   flotNumber; //compulsive
            option1 valueOfOption1; //optional
            option2 valueOfOption2; //optional
        }

    where :code:`type` and :code:`value` are always compulsive keys, 
    and sometime the :code:`value` key is just a placeholder but have to be there.
    :code`option*` represents some optional parameters for a special boundary condition,
    e.g. :code:`qmax` for :code:`HydrothermalHeatFlux` shown blow.

Basic boundary conditions
--------------------------------

- **Empty BC**: :code:`empty`

The empty BC is used and only applied on non-computed patches for one-dimensional and two-dimensional models. See :numref:`lst:BC_empty` for example.

.. code-block:: cpp
    :caption: Example of empty BC for a 2D model
    :name: lst:BC_empty

    frontAndBack
    {
        type            empty;
    }

- **Fixed value BC**: :code:`fixedValue`

This is the basic and commonly used Dirichlet BC in OpenFOAM, 
:math:`f=f_0\ on\ \partial \Omega`, where :math:`f` denotes some field and :math:`\Omega` represents a boundary patch (*same meaning as belows*).
See :numref:`lst:BC_fixedValue` for example.

.. code-block:: cpp
    :caption: Example of fixedValue BC
    :name: lst:BC_fixedValue

    bottom
    {
        type            fixedValue;
        value           uniform 473.15;//473.15 K = 200 C
    }

- **Fixed gradient**: :code:`fixedGradient`

Just like its name, fixedGradient specify a Neumann boundary condition on a patch. 
:math:`\nabla f=g_0\ on\ \partial \Omega`.
See :numref:`lst:BC_fixedGradient` for example.

.. code-block:: cpp
    :caption: Example of fixedGradient BC.
    :name: lst:BC_fixedGradient

    bottom
    {
        type            fixedGradient;
        gradient        0.005; //required
    }

- **Zero gradient**: :code:`zeroGradient`

It is a special case of :code:`fixedGradient`. 
:math:`\nabla f=0\ on\ \partial \Omega`.
See :numref:`lst:BC_zeroGradient` for example.

.. code-block:: cpp
    :caption: Example of zeroGradient BC for temperature.
    :name: lst:BC_zeroGradient

    right
    {
        type            zeroGradient;
    }

.. tip:: 
    :code:`zeroGradient` **is always applied for permeability**.
    Because permeability is not a primary variable and thus dont't need to solve it.
    But we have to regard it as a field variable just like temperature to initialize the field value, because permeability in our model is not always uniform distribution.
    Therefore we have to specify a boundary condition for permeability.

- **Fixed flux pressure**: :code:`fixedFluxPressure`

This boundary condition sets the pressure gradient to the provided value such that the flux on the boundary is that specified by the velocity boundary condition.
This :code:`fixedFluxPressure` BC for pressure :code:`p` is commonly combined with :code:`fixedValue` BC for velocity :code:`U`, 
and of course the velocity field :code:`U` have to be set in :code:`0` folder even though :code:`U` is not a primary variable.
see :numref:`lst:BC_fixedFluxPressure` for example.

.. tip::
    We highly recommend the new defined :code:`noFlux` or :code:`hydrothermalMassFluxPressure` (see Pressure_ section) for Neumann boundary condition of pressure.

.. code-block:: cpp
    :caption: Example of fixedFluxPressure BC
    :name: lst:BC_fixedFluxPressure

    right
    {
        type            fixedFluxPressure;
    }

- **Inlet and outlet BC**: :code:`inletOutlet`

This is a generic outflow boundary condition and is commonly applied to temperature :code:`T` at seafloor boundary.
It is a mixed boundary condition that using :code:`zeroGradient` BC when fluid flow out of the boundary and using a :code:`fixedValue` BC when fluid flow into the boundary.
See :numref:`lst:BC_inletOutlet` for example and options.

.. code-block:: cpp
    :caption: Example of inletOutlet BC
    :name: lst:BC_inletOutlet

    top
    {
        type            inletOutlet;
        phi                     phi; //optional
        inletValue      uniform 278.15; //required, fixed value for inflow
        value           uniform 278.15; //required, recommend the same value as inletValue
    }

Customized boundary conditions 
------------------------------------

Pressure 
^^^^^^^^^^^^^

The following customized boundary conditions of pressure :code:`p` are designed for seafloor hydrothermal models.

- **Zero mass flux BC**: :code:`noFlux`

This boundary condition is always applied on impermeable insulting boundary, e.g. side wall.
See :numref:`lst:BC_noFlux` for example and options.

.. code-block:: cpp
    :caption: Example of noFlux BC
    :name: lst:BC_noFlux

    left
    {
        type            noFlux;
    }
    right
    {
        type            noFlux;
    }


- **Seafloor BC**: :code:`submarinePressure`

This is a spatial coordinate dependent Dirichlet BC and is derived from :code:`fixedValue` BC.
The pressure boundary value is the hydrostatic pressure on the boundary patch, 
which is calculated from coordinate :math:`y` of the patch.
This is designed for seafloor boundary.
See :numref:`lst:BC_submarinePressure` for example.

.. code-block:: cpp
    :caption: Example of submarinePressure BC
    :name: lst:BC_submarinePressure

    top
    {
        type            submarinePressure;
    }



- **Mass flux BC**: :code:`hydrothermalMassFluxPressure`

According Darcy's law :eq:`eq:darcy`, 
gradient of pressure can be expressed by velocity, thus expressed by mass flux.
See :numref:`lst:BC_hydrothermalMassFluxPressure` for example.

.. code-block:: cpp
    :caption: Example of hydrothermalMassFluxPressure BC
    :name: lst:BC_hydrothermalMassFluxPressure

    bottom
    {
        type    hydrothermalMassFluxPressure;
        q       uniform -0.015; // inflow
    }

where :code:`q` in the dictionary denotes mass flux value with unit of :math:`kg/m^2/s`. 
If mass flux represents inflow through the boundary, 
the value is negative, otherwist is positive.

Temperature
^^^^^^^^^^^^^^

- **Heat flux BC**: :code:`hydrothermalHeatFlux`

A commonly used Neumann boundary condition of temperature :code:`T` in hydrothermal modeling is heat flux (:math:`W/m^2`) BC.
For example, it is applied on bottom boundary representing heat source.
A basic example is shown in :numref:`lst:BC_hydrothermalHeatFlux`, 
heat flux on the boundary patch (named :code:`heatsource`) is a constant equal to :math:`5\ W/m^2`.

.. code-block:: cpp
    :caption: Example of hydrothermalHeatFlux BC
    :name: lst:BC_hydrothermalHeatFlux

    heatsource
    {
        type        HydrothermalHeatFlux;
        shape       fixed; //Optional, default is fixed.
        q           uniform 5; //W/m^2
        value       uniform 0; //Placeholder
    }

The :code:`hydrothermalHeatFlux` also support Gaussian shape heat flux, see equation :eq:`eq:gauss_hf` and :numref:`fig:gauss_hf`.

.. math::
    :label: eq:gauss_hf

    q_h(x,z) = q_{min} + (q_{max}-q_{min})e^{-\frac{(x-x_0)^2 + (y-z_0)^2}{2c^2}}

See :numref:`lst:BC_hydrothermalHeatFlux_2D` and :numref:`lst:BC_hydrothermalHeatFlux_3D` for 2D and 3D example, respectively.

.. code-block:: cpp
    :caption: Example of Gaussian shape heat flux BC for 2D model (see also :numref:`fig:gauss_hf`)
    :name: lst:BC_hydrothermalHeatFlux_2D

    bottom
    {
        type        hydrothermalHeatFlux;
        q           uniform 0.05; //placeholder
        value       uniform 0; //placeholder
        shape       gaussian2d;
        x0          0;
        qmax        5;
        qmin        0.05;
        c           500;
    }

.. figure:: /_figures/Gaussian_hf_2d.*
   :width: 500 px
   :align: center
   :name: fig:gauss_hf

   Gaussian shape heat flux curve corresponding to :numref:`lst:BC_hydrothermalHeatFlux_2D`.

.. code-block:: cpp
    :caption: Example of Gaussian shape heat flux BC for 3D model
    :name: lst:BC_hydrothermalHeatFlux_3D

    bottom
    {
        type        hydrothermalHeatFlux;
        q           uniform 0.05; //placeholder
        value       uniform 0; //placeholder
        shape       gaussian2d;
        x0          0;
        z0          0;
        qmax        5;
        qmin        0.5;
        c           500;
    }

Coded boundary conditions
--------------------------------------



Thermophysical model
=======================
