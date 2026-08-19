# Compiler settings used for every source file.
CC = gcc
CFLAGS = -Wall -Wextra -g

# Final program name and the source/object files used to build it.
TARGET = a.out
SRC = main.c operations.c validate.c
OBJ = main.o operations.o validate.o

# Link all compiled object files into the calculator program.
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

# Recompile a file whenever its source or the shared header changes.
main.o: main.c apc.h
	$(CC) $(CFLAGS) -c main.c -o main.o

operations.o: operations.c apc.h
	$(CC) $(CFLAGS) -c operations.c -o operations.o

validate.o: validate.c apc.h
	$(CC) $(CFLAGS) -c validate.c -o validate.o

# Remove generated build files and start fresh.
clean:
	rm -f $(OBJ) $(TARGET)
