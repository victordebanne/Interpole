.PHONY: all clean

all : 
	mkdir -p bin
	gcc src/*.c -o bin/program 

clean : 
	rm -f /bin/program

