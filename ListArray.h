#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <ostream>
#include <stdexcept>
#include "List.h"

template <typename T>
class ListArray : public List<T> {

    private:
        T* arr;
        int max;
        int n;
        static const int MINSIZE = 2;

        // Redimensiona el array a new_size elementos, conservando el contenido.
        void resize(int new_size) {
            T* new_arr = new T[new_size];
            int to_copy = (n < new_size) ? n : new_size;
            for (int i = 0; i < to_copy; i++) {
                new_arr[i] = arr[i];
            }
            delete[] arr;
            arr = new_arr;
            max = new_size;
        }

    public:
        ListArray() : arr(new T[MINSIZE]), max(MINSIZE), n(0) {}

        ~ListArray() override {
            delete[] arr;
        }

        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posición inválida!");
            }
            if (n == max) {
                resize(2 * max);
            }
            for (int i = n; i > pos; i--) {
                arr[i] = arr[i - 1];
            }
            arr[pos] = e;
            n++;
        }

        void append(T e) override {
            insert(n, e);
        }

        void prepend(T e) override {
            insert(0, e);
        }

        T remove(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición inválida!");
            }
            T e = arr[pos];
            for (int i = pos; i < n - 1; i++) {
                arr[i] = arr[i + 1];
            }
            n--;
            if (max > MINSIZE && n < max / 4) {
                resize(max / 2);
            }
            return e;
        }

        T get(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición inválida!");
            }
            return arr[pos];
        }

        T operator[](int pos) {
            return get(pos);
        }

        int search(T e) override {
            for (int i = 0; i < n; i++) {
                if (arr[i] == e) {
                    return i;
                }
            }
            return -1;
        }

        bool empty() override {
            return n == 0;
        }

        int size() override {
            return n;
        }

        friend std::ostream& operator<<(std::ostream &out, ListArray<T> &list) {
            if (list.empty()) {
                out << "List => []";
                return out;
            }
            out << "List => [";
            for (int i = 0; i < list.size(); i++) {
                out << "\n  " << list.get(i);
            }
            out << "\n]";
            return out;
        }
};

#endif
