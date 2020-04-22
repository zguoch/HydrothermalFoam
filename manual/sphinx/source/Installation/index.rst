.. _installation:

*******************
Installation
*******************

.. include:: ../include.rst_

There are two ways to install |foam|. 
The easiest way is intalling via Docker image, see section of `Docker image`_.
Another way is building from source code if user has experience of OpenFOAM installation, see section of `Build from source`_.



Docker image
===================
In order to quick start to use |foam| for non-Ubuntu users, 
we provided a pre-compiled docker image which can be found on `Docker Hub <https://hub.docker.com/repository/docker/zguo/hydrothermalfoam>`_ repository,
named `zguo/hydrothermalfoam <https://hub.docker.com/repository/docker/zguo/hydrothermalfoam>`_.
It's pretty simple to install |foam| via Docker, all the steps are summarized below,

1. Install Docker and keep it running.

2. Pull the docker image of |foam|

.. code-block:: bash
   :linenos:

   docker pull zguo/hydrothermalfoam

3. Install a container from the docker image by running shell script which can be fond in source code directory of `docker <https://gitlab.com/gmdpapers/hydrothermalfoam/-/tree/master/docker>`_ (see listing of `Example script tested on Mac OS`_). The :code:`directorynamedHydrothermalFoam_runs` directory is a shared folder between the container and host machine. 

.. literalinclude:: ../../../../docker/installMacHydrothermalFoam.sh
   :language: bash
   :emphasize-lines: 15
   :linenos:
   :lines: 29-
   :caption: Example script tested on Mac OS ( `docker <https://gitlab.com/gmdpapers/hydrothermalfoam/-/tree/master/docker>`_ )
   :name: Example script tested on Mac OS

.. literalinclude:: ../../../../docker/installWindowsHydrothermalFoam.ps1
   :language: bat
   :emphasize-lines: 15
   :linenos:
   :lines: 29-
   :caption: Example script tested on Windows
   :name: Example script tested on Windows

Build from source
==========================

.. figure:: /_figures/filetree_main.*
   :width: 500 px
   :align: center

   Folder/file layout of HydrothermalFoam.

