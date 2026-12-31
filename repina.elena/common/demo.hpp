#ifndef DEMO_HPP
#define DEMO_HPP

#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include "shape.hpp"

namespace repina {
    namespace demo {

        inline bool checkInput() {
            if (!std::cin) {
                std::cerr << "Input error\n";
                return false;
            }
            return true;
        }

        template <class Getter>
        rectangle_t allFrame(std::size_t length, Getter get) {
            if (length == 0) {
                throw std::invalid_argument("Empty collection");
            }

            rectangle_t firstFrame = get(0).getFrameRect();

            double minX = firstFrame.pos.x - firstFrame.width / 2.0;
            double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
            double minY = firstFrame.pos.y - firstFrame.height / 2.0;
            double maxY = firstFrame.pos.y + firstFrame.height / 2.0;

            for (std::size_t i = 1; i < length; i++) {
                rectangle_t frame = get(i).getFrameRect();

                minX = std::min(minX, frame.pos.x - frame.width / 2.0);
                maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
                minY = std::min(minY, frame.pos.y - frame.height / 2.0);
                maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
            }

            rectangle_t rect;
            rect.width = maxX - minX;
            rect.height = maxY - minY;
            rect.pos.x = (minX + maxX) / 2.0;
            rect.pos.y = (minY + maxY) / 2.0;

            return rect;
        }

        template <class Getter>
        void scaleShapes(std::size_t length, Getter get,
                         point_t newpoint, double k) {
            if (!std::isfinite(k) || k <= 0 ||
                !std::isfinite(newpoint.x) ||
                !std::isfinite(newpoint.y)) {
                throw std::invalid_argument("Invalid scaling parameters");
            }

            for (std::size_t i = 0; i < length; i++) {
                Shape& shape = get(i);

                rectangle_t before = shape.getFrameRect();

                shape.move(newpoint);

                rectangle_t after = shape.getFrameRect();

                double dx = before.pos.x - after.pos.x;
                double dy = before.pos.y - after.pos.y;

                shape.scale(k);
                shape.move(dx * k, dy * k);
            }
        }

        template <class Getter>
        void printShapes(std::size_t length, Getter get) {
            double sum = 0.0;

            for (std::size_t i = 0; i < length; i++) {
                const Shape& shape = get(i);

                double area = shape.getArea();
                sum += area;

                std::cout << area << "\n";

                rectangle_t frame = shape.getFrameRect();

                std::cout << frame.width << " "
                          << frame.height << " "
                          << frame.pos.x << " "
                          << frame.pos.y << "\n";
            }

            std::cout << sum << "\n";

            rectangle_t totalFrame = allFrame(length, get);

            std::cout << totalFrame.width << " "
                      << totalFrame.height << " "
                      << totalFrame.pos.x << " "
                      << totalFrame.pos.y << "\n";
        }
    }
}

#endif
