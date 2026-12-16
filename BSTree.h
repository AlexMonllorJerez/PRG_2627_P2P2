#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {

private:

    int nelem;
    BSNode<T>* root;

    // BUSQUEDA RECURSIVA
    BSNode<T>* search(BSNode<T>* n, T e) const {

        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }

        if (n->elem < e) {
            return search(n->right, e);
        }

        if (n->elem > e) {
            return search(n->left, e);
        }

        return n;
    }

    // INSERCION RECURSIVA
    BSNode<T>* insert(BSNode<T>* n, T e) {

        if (n == nullptr) {
            return new BSNode<T>(e);
        }

        if (n->elem == e) {
            throw std::runtime_error("Duplicated element!");
        }

        if (n->elem < e) {
            n->right = insert(n->right, e);
        }
        else {
            n->left = insert(n->left, e);
        }

        return n;
    }

    // RECORRIDO INORDEN
    void print_inorder(
        std::ostream& out,
        BSNode<T>* n
    ) const {

        if (n != nullptr) {

            print_inorder(out, n->left);

            out << n->elem << " ";

            print_inorder(out, n->right);
        }
    }

    // DEVUELVE EL MAXIMO
    T max(BSNode<T>* n) const {

        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }

        if (n->right != nullptr) {
            return max(n->right);
        }

        return n->elem;
    }

    // ELIMINA EL MAXIMO
    BSNode<T>* remove_max(BSNode<T>* n) {

        if (n->right == nullptr) {

            BSNode<T>* aux = n->left;

            delete n;

            return aux;
        }

        n->right = remove_max(n->right);

        return n;
    }

    // ELIMINACION RECURSIVA
    BSNode<T>* remove(BSNode<T>* n, T e) {

        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }

        if (n->elem < e) {

            n->right = remove(n->right, e);

        }
        else if (n->elem > e) {

            n->left = remove(n->left, e);

        }
        else {

            // DOS HIJOS
            if (n->left != nullptr &&
                n->right != nullptr) {

                n->elem = max(n->left);

                n->left = remove_max(n->left);

            }

            // UNO O NINGUN HIJO
            else {

                BSNode<T>* aux = n;

                if (n->left != nullptr) {
                    n = n->left;
                }
                else {
                    n = n->right;
                }

                delete aux;
            }
        }

        return n;
    }

    // LIBERAR MEMORIA
    void delete_cascade(BSNode<T>* n) {

        if (n != nullptr) {

            delete_cascade(n->left);

            delete_cascade(n->right);

            delete n;
        }
    }

public:

    // CONSTRUCTOR
    BSTree() {

        root = nullptr;

        nelem = 0;
    }

    // DESTRUCTOR
    ~BSTree() {

        delete_cascade(root);

        root = nullptr;

        nelem = 0;
    }

    // TAMANO
    int size() const {

        return nelem;
    }

    // BUSQUEDA PUBLICA
    T search(T e) const {

        return search(root, e)->elem;
    }

    // OPERADOR []
    T operator[](T e) const {

        return search(e);
    }

    // INSERCION PUBLICA
    void insert(T e) {

        root = insert(root, e);

        nelem++;
    }

    // ELIMINACION PUBLICA
    void remove(T e) {

        root = remove(root, e);

        nelem--;
    }

    // OPERADOR <<
    friend std::ostream& operator<<(
        std::ostream& out,
        const BSTree<T>& bst
    ) {

        bst.print_inorder(out, bst.root);

        return out;
    }

};

#endif
