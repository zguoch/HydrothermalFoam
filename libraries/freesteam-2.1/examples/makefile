CC = g++
PROM = freesteam_test
binDIR=.
CFLAGS = -I/usr/local/include
DEPS = $(shell find . -name "*.h")
SRC = $(shell find . -name "*.c")
OBJ = $(SRC:%.cpp=%.o)

$(PROM): $(OBJ)
	$(CC) -o $(binDIR)/$(PROM) $(OBJ) $(CFLAGS)  -L/usr/local/lib -lfreesteam

%.o:%.cpp $(DEPS)
	$(CC) -c $< -o $@ $(CFLAGS) 

clean:
	rm -rf $(OBJ)