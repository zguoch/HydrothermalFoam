
#include "HydrothermalSinglePhaseDarcyFoam.H"
#include "mpi.h"
void test();
int main(int argc, char *argv[])
{  
    // Foam::ParRunControl parRunControl_;
    // parRunControl_.runPar(argc, argv, true);
    // return 0;
    // // std::cout<<"hello world\n";
    // // test_run(argc,argv);
    Foam::argList args(argc, argv);
    if (!args.checkRootCase())
    {
        Foam::FatalError.exit();
    }
    cAspectFoam aspectFoam(&args);
    
    // test();
    // MPI_Barrier(MPI_COMM_WORLD);
    // int numprocs, myid, source;
    // MPI_Status status;
    // char message[100];
    // // MPI_Init(&argc, &argv);
    // MPI_Comm_rank(MPI_COMM_WORLD, &myid);
    // MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    // std::cout<<"I am "<<myid<<" of "<<numprocs<<"success\n";
    // MPI_Barrier(MPI_COMM_WORLD);

    aspectFoam.test_run();

    return 0;
}

void test()
{
    int numprocs, myid, source;
    MPI_Status status;
    char message[100];
    // MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);

    if(myid==0)
    {
        for (size_t i = 0; i < 999999999; i++)
        {
            4*4;
        }
        
    }
    std::string pathname="aaa/processor"+std::to_string(myid);
    std::string cmd_mkdir = "mkdir -p "+pathname;
    system(cmd_mkdir.c_str());
    std::cout<<"processor "<<myid<<" done\n";
}