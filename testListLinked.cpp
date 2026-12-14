#include <iostream>
#include <stdexcept>
#include <string>
#include "ListLinked.h"

// Ejecuta la operación f y muestra la excepción que lanza (si la lanza).
template <typename F>
static void run(const std::string &label, F f) {
    try {
        f();
        std::cout << label << " => no exception!" << std::endl;
    } catch (const std::out_of_range &e) {
        std::cout << label << " => std::out_of_range: " << e.what() << std::endl;
    } catch (const std::invalid_argument &e) {
        std::cout << label << " => std::invalid_argument: " << e.what() << std::endl;
    } catch (const std::runtime_error &e) {
        std::cout << label << " => std::runtime_error: " << e.what() << std::endl;
    }
}

int main() {
    ListLinked<int> l;

    std::cout << l << std::endl;
    std::cout << "size(): " << l.size() << std::endl;
    std::cout << "empty(): " << (l.empty() ? "true" : "false") << std::endl;
    std::cout << std::endl;

    l.append(-5);
    l.append(0);
    l.append(5);
    l.append(10);

    std::cout << l << std::endl;
    std::cout << "size(): " << l.size() << std::endl;
    std::cout << "empty(): " << (l.empty() ? "true" : "false") << std::endl;
    std::cout << std::endl;

    std::cout << "l.get(0) => " << l.get(0) << "; l[0] => " << l[0] << std::endl;
    std::cout << "l.get(3) => " << l.get(3) << "; l[3] => " << l[3] << std::endl;
    std::cout << std::endl;

    std::cout << "l.remove(3) => " << l.remove(3) << ": " << std::endl;
    std::cout << "l.remove(1) => " << l.remove(1) << ": " << std::endl;
    std::cout << "l.remove(0) => " << l.remove(0) << ": " << std::endl;
    std::cout << std::endl;

    std::cout << l << std::endl;
    std::cout << "size(): " << l.size() << std::endl;
    std::cout << "empty(): " << (l.empty() ? "true" : "false") << std::endl;
    std::cout << std::endl;

    l.prepend(33);
    l.append(14);

    std::cout << l << std::endl;
    std::cout << "size(): " << l.size() << std::endl;
    std::cout << "empty(): " << (l.empty() ? "true" : "false") << std::endl;
    std::cout << std::endl;

    std::cout << "l.search(14) => " << l.search(14) << std::endl;
    std::cout << "l.search(55) => " << l.search(55) << std::endl;

    run("l.insert(-1, 99)", [&l]() { l.insert(-1, 99); });
    run("l.insert(4, 99)", [&l]() { l.insert(4, 99); });
    run("l.get(-1)", [&l]() { l.get(-1); });
    run("l.get(3)", [&l]() { l.get(3); });
    run("l.remove(-1)", [&l]() { l.remove(-1); });
    run("l.remove(3)", [&l]() { l.remove(3); });

    return 0;
}
