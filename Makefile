all: testHashTable

bin/Dict: Dict.h
	mkdir -p bin
	g++ -c Dict.h

bin/TableEntry: TableEntry.h
	mkdir -p bin
	g++ -c TableEntry.h

bin/HashTable: HashTable.h
	mkdir -p bin
	g++ -c HashTable.h

bin/testTableEntry: testTableEntry.cpp TableEntry.h
	mkdir -p bin
	g++ -o bin/testTableEntry testTableEntry.cpp
	
bin/testHashTable: Dict.h TableEntry.h HashTable.h testHashTable.cpp
	mkdir -p bin
	g++ -o testHashTable.cpp bin/testHashTable

clean:
	rm -r *.o *.gch *.pch bin
