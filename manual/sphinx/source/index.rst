.. HydrothermalFoam documentation front page

.. include:: /include.rst_

HydrothermalFoam Manual
=======================================

.. admonition:: What's new

   - [Nov. 2020]: HydrothermalFoam is now compatible with OpenFOAM-8! The only difference is the thermo-physical model. see :numref:`installation_thermophysical` :ref:`installation_thermophysical` .
   - Dec. 2020]: Add access of **enthalpy** for IAPWS thermal-physical model. [
   - [Dec. 2020]: Add :code:`cutoffT` option for IAPWS thermal-physical model to cutoff temperature to avoid temperature higher magmatic temperature of MOR when using :code:`hydrothermalHeatFlux` boundary condition. 

Welcome to the |foam| Manual! Here you will find resources for using HydrothermalFoam and examples of what
it can do.

.. ifconfig:: language=='zh'

   .. raw:: html

      <div class="iframe-16x9">
         <iframe allowfullscreen width="560" height="315" frameborder="0" src="https://v.qq.com/txp/iframe/player.html?vid=p09599iy5yt"></iframe>
      </div>

.. ifconfig:: language=='en'

   .. raw:: html

      <div class="iframe-16x9">
         <iframe allowfullscreen width="560" height="315" frameborder="0" src="https://www.youtube.com/embed/6czcxC90gp0"></iframe>
      </div>

.. toctree::
   :maxdepth: 3
   :caption: Contents
   :numbered:

   Introduction/index.rst
   Installation/index.rst
   Models_Equations/index.rst
   Tutorial/index.rst
   Cookbooks/index.rst
   refs.rst
