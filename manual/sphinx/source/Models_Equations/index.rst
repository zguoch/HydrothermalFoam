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

The available boundary conditions of temperature and pressure for :code:`HydrothermalSinglePhaseDarcyFoam` are presented below.

Basic boundary conditions
--------------------------------

- :code:`fixedValue`

This is a basic boundary condition

- :code:`zeroGradient`

dadfafa

- :code:`fixedGradient`

dsfdsa

- :code:`fixedFluxPressure`

- :code:`inletOutlet`


Customized boundary conditions 
------------------------------------

Pressure 
^^^^^^^^^^^^^

The HydrothermalSinglePhaseDarcyFoam solver accepts Dirichlet boundary condition or Neumann boundary condition (mass flux related boundary condition).


- :code:`noFlux`


- :code:`submarinePressure`


- :code:`hydrothermalMassFluxPressure`


:code:`HydrothermalMassFluxPressure`

temperature
^^^^^^^^^^^^^^

- :code:`hydrothermalHeatFlux`


Coded boundary conditions
--------------------------------------


Thermophysical model
=======================
