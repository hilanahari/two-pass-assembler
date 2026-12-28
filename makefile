myproject: main.o macro.o createTable.o checkValid.o finalPass.o base64.o
	gcc -ansi -pedantic -g -Wall main.o macro.o createTable.o checkValid.o finalPass.o base64.o -o myproject
main.o: main.c header.h
	gcc -c -ansi -pedantic -g -Wall main.c -o main.o
macro.o: macro.c header.h
	gcc -c -ansi -pedantic -g -Wall macro.c -o macro.o
createTable.o: createTable.c header.h
	gcc -c -ansi -pedantic -g -Wall createTable.c -o createTable.o
checkValid.o: checkValid.c header.h
	gcc -c -ansi -pedantic -g -Wall checkValid.c -o checkValid.o
finalPass.o: finalPass.c header.h
	gcc -c -ansi -pedantic -g -Wall finalPass.c -o finalPass.o
base64.o: base64.c header.h
	gcc -c -ansi -pedantic -g -Wall base64.c -o base64.o

.PHONY: clean
clean:
	rm -f *.o myproject
