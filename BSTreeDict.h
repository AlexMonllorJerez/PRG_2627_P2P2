#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <iostream>
#include <ostream>
#include <stdexcept>

#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {

private:

    BSTree<TableEntry<V>>* tree;

public:

    // CONSTRUCTOR
    BSTreeDict() {

        tree = new BSTree<TableEntry<V>>();
    }

    // DESTRUCTOR
    ~BSTreeDict() {

        delete tree;

        tree = nullptr;
    }

    // INSERTAR
    void insert(std::string key, V value) {

        TableEntry<V> entry(key, value);

        tree->insert(entry);
    }

    // BUSCAR
    V search(std::string key) {

        TableEntry<V> entry(key, V{});

        return tree->search(entry).value;
    }

    // ELIMINAR
    V remove(std::string key) {

        TableEntry<V> entry(key, V{});

        V value = tree->search(entry).value;

        tree->remove(entry);

        return value;
    }

    // NUMERO DE ELEMENTOS
    int entries() {

        return tree->size();
    }

    // OPERADOR []
    V operator[](std::string key) {

        return search(key);
    }

    // OPERADOR <<
    friend std::ostream& operator<<(
        std::ostream& out,
        const BSTreeDict<V>& bs
    ) {

        out << *(bs.tree);

        return out;
    }

};

#endif
