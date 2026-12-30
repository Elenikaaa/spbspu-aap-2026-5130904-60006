#include <iostream>
#include <cstddef>
#include <stdexcept>
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/demo.hpp"

namespace repina {
    constexpr std::size_t lenShapes = 3;
    constexpr int inputError = 1;

    bool checkInput() {
        return demo::checkInput();
    }

    void printShapes(Shape* shapes[]) {
        demo::printShapes(lenShapes,
            [shapes](std::size_t i) -> Shape& {
                return *shapes[i];
            });
    }

    void scaleShapes(Shape* shapes[], point_t newpoint, double k) {
        demo::scaleShapes(lenShapes,
            [shapes](std::size_t i) -> Shape& {
                return *shapes[i];
            },
            newpoint, k);
    }
}
int main() {
    repina::point_t arr[4] = {
        {0.0, 0.0},
        {4.0, 0.0},
        {1.0, 1.0},
        {0.0, 4.0}
    };
    repina::Rectangle rect(3.0, 5.0, {3.0, 4.0});
    repina::Xquare square{3.0, {4.0, 5.0}};
    repina::Concave concave(arr[0], arr[1], arr[2], arr[3]);
    repina::Shape* shapes[repina::lenShapes]{&rect, &square, &concave};
    repina::printShapes(shapes);
    repina::point_t newp = {0.0, 0.0};
    std::cin >> newp.x >> newp.y;
    if (!repina::checkInput()) {
        return repina::inputError;
    }
    double k = 0.0;
    std::cin >> k;
    if (!repina::checkInput()) {
        return repina::inputError;
    }
    try {
        repina::scaleShapes(shapes, newp, k);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << e.what() << std::endl;
        return repina::inputError;
    }
    repina::printShapes(shapes);
}
