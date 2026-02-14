#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <print>
#include <ranges>

using namespace geometry;

namespace rng = std::ranges;
namespace views = std::ranges::views;

void PrintAllIntersections(const Shape &shape, std::span<const Shape> others) {
    std::println("\n=== Intersections ===");

    intersections::IntersectionVisitor visitor;

    for (const auto &other : others) {
        try {
            auto result = std::visit(visitor, shape, other);
            if (result.has_value()) {
                std::println("Пересечение найдено в точке {} между фигурами {} и {}", *result, shape, other);
            } else {
                std::println("Фигуры {} и {} не пересекаются", shape, other);
            }
        } catch (const std::logic_error &) {
            continue;
        }
    }
}

void PrintDistancesFromPointToShapes(Point2D p, std::span<const Shape> shapes) {
    std::println("\n=== Distance from Point Test ===");

    auto first_five = shapes | views::take(5);

    for (const auto &shape : first_five) {
        double distance = queries::DistanceToPoint(shape, p);
        std::println("Расстояние от точки {} до фигуры {} равно {:.2f}", p, shape, distance);
    }
}

void PerformShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Analysis ===");

    auto collisions = utils::FindAllCollisions(shapes);
    std::println("Найдено {} коллизий (пересечений bounding boxes)", collisions.size());
    for (const auto &[s1, s2] : collisions | views::take(3)) {
        std::println("  Коллизия: {} и {}", s1, s2);
    }

    if (auto highest_idx = utils::FindHighestShape(shapes)) {
        std::println("Самая высокая фигура (индекс {}): {}, высота = {:.2f}",
                     *highest_idx, shapes[*highest_idx], queries::GetHeight(shapes[*highest_idx]));
    }

    if (shapes.size() >= 2) {
        if (auto dist = queries::DistanceBetweenShapes(shapes[0], shapes[1])) {
            std::println("Расстояние между фигурами {} и {}: {:.2f}", shapes[0], shapes[1], *dist);
        } else {
            std::println("Расстояние между фигурами не поддерживается");
        }
    }
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    auto high_shapes = shapes | views::filter([](const Shape &s) { return queries::GetHeight(s) > 50.0; }) | views::take(3);

    std::println("Фигуры выше 50.0:");
    for (const auto &shape : high_shapes) {
        std::println("  {}, высота = {:.2f}", shape, queries::GetHeight(shape));
    }

    if (!shapes.empty()) {
        auto min_it = rng::min_element(shapes, [](const Shape &a, const Shape &b) {
            return queries::GetHeight(a) < queries::GetHeight(b);
        });
        auto max_it = rng::max_element(shapes, [](const Shape &a, const Shape &b) {
            return queries::GetHeight(a) < queries::GetHeight(b);
        });

        std::println("Фигура с наименьшей высотой: {}, высота = {:.2f}", *min_it, queries::GetHeight(*min_it));
        std::println("Фигура с наибольшей высотой: {}, высота = {:.2f}", *max_it, queries::GetHeight(*max_it));
    }
}

int main() {
    std::vector<Shape> shapes = utils::ParseShapes(
        "circle 5 5 3; "
        "line 0 0 10 10; "
        "triangle 15 0 20 0 17.5 5; "
        "rectangle 0 10 5 3; "
        "polygon 25 5 4 6; "
        "circle 15 15 2"
    );
    std::println("Parsed {} shapes", shapes.size());

    for (auto i : views::iota(0uz, shapes.size())) {
        std::println("Фигура {}: {}, высота = {:.2f}", i, shapes[i], queries::GetHeight(shapes[i]));
    }

    //
    // Вызываем разработанные функции
    //
    PrintAllIntersections(shapes[0], shapes);

    PrintDistancesFromPointToShapes(Point2D{10.0, 10.0}, shapes);

    PerformShapeAnalysis(shapes);

    PerformExtraShapeAnalysis(shapes);

    //
    // Рисуем все фигуры
    //
    // Важно: после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 2ой график
    //
    geometry::visualization::Draw(shapes);

    //
    // Формируем список из вершин всех фигур
    //
    std::vector<Point2D> points;

    for (const auto &shape : shapes) {
        std::visit([&points](const auto &s) {
            auto vertices = s.Vertices();
            if constexpr (std::is_same_v<decltype(vertices), std::vector<Point2D>>) {
                points.insert(points.end(), vertices.begin(), vertices.end());
            } else if constexpr (std::is_same_v<decltype(vertices), std::span<const Point2D>>) {
                points.insert(points.end(), vertices.begin(), vertices.end());
            } else {
                points.insert(points.end(), vertices.begin(), vertices.end());
            }
        }, shape);
    }

    //
    // Находим список точек, для построения выпуклой оболочки - convex hull - алгоритмом Грэхема
    // Создаём из них объект класса `Polygon` и добавляем его в список shapes
    // Рисуем все фигуры
    //

    if (auto hull_result = convex_hull::GrahamScan(points)) {
        std::println("\nВыпуклая оболочка построена из {} точек", hull_result->size());
        shapes.push_back(Polygon{std::move(*hull_result)});
        geometry::visualization::Draw(shapes);
    } else {
        std::println("Ошибка построения выпуклой оболочки: {}", hull_result.error());
    }

    //
    // после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 3ий график
    //

    {
        std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

        if (auto triangulation_result = triangulation::DelaunayTriangulation(points)) {
            std::println("\nТриангуляция Делоне построена из {} треугольников", triangulation_result->size());

            std::vector<Shape> triangle_shapes;
            for (const auto &dt : *triangulation_result) {
                triangle_shapes.push_back(Triangle{dt.a, dt.b, dt.c});
            }

            geometry::visualization::Draw(triangle_shapes);
        } else {
            std::println("Ошибка триангуляции Делоне: {}", triangulation_result.error());
        }
    }
    return 0;
}
