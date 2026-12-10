#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "/home/alumno.upv.es/epormar1/W/PRA/P1/P1/src/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n, max;
	ListLinked<TableEntry<V>>* table;
	int h(string key) {
            int sum = 0;
            for (size_t i = 0; i < key.length(); i++) {
                sum += int(key.at(i));
            }
            return sum % max;
        }

    public:
        //Dict.h
	void insert(string key, V value) override {
	    int pos = h(key);
            if (table[pos].search(TableEntry<V>(key)) != -1) {
                throw runtime_error("Key '" + key + "' already exists!");
            }
            table[pos].prepend(TableEntry<V>(key, value));
            n++;
        }	
	
	V search(string key) override {
            int pos = h(key);
            int idx = table[pos].search(TableEntry<V>(key));
            if (idx == -1) {
                throw runtime_error("Key '" + key + "' not found!");
            }
            return table[pos].get(idx).value;
        }

        V remove(string key) override {
            int pos = h(key);
            int idx = table[pos].search(TableEntry<V>(key));
            if (idx == -1) {
                throw runtime_error("Key '" + key + "' not found!");
            }
            TableEntry<V> entry = table[pos].remove(idx);
            n--;
            return entry.value;
        }

        int entries() override {
            return n;
        }

       	//HashTable
	HashTable(int size) {
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[size];
        }

	~HashTable() {
            delete[] table;
        }

	int capacity() {
            return max;
        }

	V operator[](string key) {
            return search(key);
        }

        friend ostream& operator<<(ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "==============\n\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n\n";
                out << th.table[i] << "\n\n";
            }
            out << "==============\n";
            return out;
        }
};

#endif
