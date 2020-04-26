.. include:: /include.rst_

.. _cookbook_noUniformFixedBC:

Nonuniform fixed temperature BC
---------------------------------

This exmple, based on :ref:`cookbook_helloworld`, presents how to set a nonuniform fixed boundary condition by using :code:`codedFixedValue` BC type (see :numref:`lst:noUniformFixedBC:T`)

.. literalinclude:: /../../../cookbooks/noUniformFixedBC/0/T
   :language: bash
   :linenos:
   :lines: 37-51
   :emphasize-lines: 7, 13
   :caption: Example of nonuniform boundary condition: :code:`codedFixedValue`.
   :name: lst:noUniformFixedBC:T

The model geometry and boundary conditions are shown in :numref:`fig:noUniformFixedBC`.

.. figure:: /_figures/model_noUniformFixedBC.*
   :align: center
   :name: fig:noUniformFixedBC

   The geometry and boundary conditions of the :ref:`cookbook_noUniformFixedBC` model.

The temperature result is shown in :numref:`fig:noUniformFixedBC:result_T`

.. figure:: /_figures/T_noUniformFixedBC.*
   :align: center
   :name: fig:noUniformFixedBC:result_T

   Temperature result of the :ref:`cookbook_noUniformFixedBC` model.
