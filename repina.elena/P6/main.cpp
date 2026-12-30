#include <iostream>
#include <memory>
#include <stdexcept>
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/demo.hpp"
#include "composite-shape.hpp"

namespace repina {
    void appendOwned(CompositeShape& shapes, Shape* shape) {
        std::unique_ptr<Shape> ptr(shape);
        shapes.append(ptr.get());
        ptr.release();
    }
}

int main() {
    try {
        repina::point_t arr[4] = {
            {0.0, 0.0},
            {4.0, 0.0},
            {1.0, 1.0},
            {0.0, 4.0}
        };

        repina::CompositeShape shapes;

        repina::Rectangle* rect = new repina::Rectangle(
            3.0, 5.0, {3.0, 4.0});
        repina::appendOwned(shapes, rect);

        repina::Xquare* square = new repina::Xquare(
            3.0, {4.0, 5.0});
        repina::appendOwned(shapes, square);

        repina::Concave* concave = new repina::Concave(
            arr[0], arr[1], arr[2], arr[3]);
        repina::appendOwned(shapes, concave);

        auto getShape = [&shapes](std::size_t i) -> repina::Shape& {
            return shapes.get(i);
        };

        repina::demo::printShapes(shapes.size(), getShape);

        repina::point_t newp{0.0, 0.0};
        double k = 0.0;

        std::cin >> newp.x >> newp.y >> k;

        if (!repina::demo::checkInput()) {
            return 1;
        }

        repina::demo::scaleShapes(shapes.size(), getShape, newp, k);

        repina::demo::printShapes(shapes.size(), getShape);
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }

    return 0;
}