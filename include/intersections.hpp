#pragma once
#include "geometry.hpp"
#include <cmath>
#include <optional>

namespace geometry::intersections {

/*
 * Класс для поиска пересечений между двумя фигурами
 *
 * Требуется организовать возможность нахождения пересечений только для следующих комбинаций фигур:
 *    - Line   & Line
 *    - Line   & Circle
 *    - Circle & Circle
 *
 * Для всех остальных требуется выбросить исключение std::logic_error
 */
class IntersectionVisitor {
public:
    std::optional<Point2D> operator()(const Line &l1, const Line &l2) const {
        Point2D p1 = l1.start, p2 = l1.end;
        Point2D p3 = l2.start, p4 = l2.end;

        double x1 = p1.x, y1 = p1.y, x2 = p2.x, y2 = p2.y;
        double x3 = p3.x, y3 = p3.y, x4 = p4.x, y4 = p4.y;

        double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

        if (std::abs(denom) < 1e-10) {
            return std::nullopt;
        }

        double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;
        double u = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / denom;

        if (t >= 0 && t <= 1 && u >= 0 && u <= 1) {
            return Point2D{x1 + t * (x2 - x1), y1 + t * (y2 - y1)};
        }

        return std::nullopt;
    }

    std::optional<Point2D> operator()(const Line &l, const Circle &c) const {
        Point2D d = l.end - l.start;
        Point2D f = l.start - c.center_p;

        double a = d.Dot(d);
        double b = 2 * f.Dot(d);
        double c_val = f.Dot(f) - c.radius * c.radius;

        double discriminant = b * b - 4 * a * c_val;

        if (discriminant < 0) {
            return std::nullopt;
        }

        discriminant = std::sqrt(discriminant);

        double t1 = (-b - discriminant) / (2 * a);
        double t2 = (-b + discriminant) / (2 * a);

        if (t1 >= 0 && t1 <= 1) {
            return Point2D{l.start.x + t1 * d.x, l.start.y + t1 * d.y};
        }

        if (t2 >= 0 && t2 <= 1) {
            return Point2D{l.start.x + t2 * d.x, l.start.y + t2 * d.y};
        }

        return std::nullopt;
    }

    std::optional<Point2D> operator()(const Circle &c, const Line &l) const { return (*this)(l, c); }

    std::optional<Point2D> operator()(const Circle &c1, const Circle &c2) const {
        double d = c1.center_p.DistanceTo(c2.center_p);

        if (d > c1.radius + c2.radius || d < std::abs(c1.radius - c2.radius) || d < 1e-10) {
            return std::nullopt;
        }

        double a = (c1.radius * c1.radius - c2.radius * c2.radius + d * d) / (2 * d);
        double h = std::sqrt(c1.radius * c1.radius - a * a);

        Point2D p2 = c1.center_p + (c2.center_p - c1.center_p) * (a / d);

        Point2D dir = c2.center_p - c1.center_p;
        Point2D perp{-dir.y / d, dir.x / d};

        return Point2D{p2.x + h * perp.x, p2.y + h * perp.y};
    }

    template <typename T1, typename T2>
    std::optional<Point2D> operator()(const T1 &, const T2 &) const {
        throw std::logic_error("Intersection not supported for these shapes");
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) { return std::nullopt; }

}  // namespace geometry::intersections