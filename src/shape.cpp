// Windows 平台需要在 <cmath> 之前定义 _USE_MATH_DEFINES 才能使用 M_PI
#define _USE_MATH_DEFINES
#include <cmath>

#include "shape.h"
#include <sstream>
#include <stdexcept>
#include <algorithm>

namespace geometry {

// Shape base class
std::string Shape::describe() const {
    std::ostringstream oss;
    oss << name() << " [Area: " << area() << ", Perimeter: " << perimeter() << "]";
    return oss.str();
}

// Point
double Point::distanceTo(const Point& other) const {
    double dx = x_ - other.x_;
    double dy = y_ - other.y_;
    return std::sqrt(dx * dx + dy * dy);
}

// Circle
Circle::Circle(const Point& center, double radius)
    : center_(center), radius_(radius) {
    if (radius <= 0) {
        valid_ = false;
    }
}

double Circle::area() const {
    if (!valid_) return 0;
    return M_PI * radius_ * radius_;
}

double Circle::perimeter() const {
    if (!valid_) return 0;
    return 2 * M_PI * radius_;
}

void Circle::setRadius(double r) {
    if (r > 0) {
        radius_ = r;
        valid_ = true;
    } else {
        valid_ = false;
    }
}

// Rectangle
Rectangle::Rectangle(const Point& topLeft, double width, double height)
    : topLeft_(topLeft), width_(width), height_(height) {
    if (width <= 0 || height <= 0) {
        valid_ = false;
    }
}

double Rectangle::area() const {
    if (!valid_) return 0;
    return width_ * height_;
}

double Rectangle::perimeter() const {
    if (!valid_) return 0;
    return 2 * (width_ + height_);
}

double Rectangle::diagonal() const {
    if (!valid_) return 0;
    return std::sqrt(width_ * width_ + height_ * height_);
}

// Square
Square::Square(const Point& topLeft, double side)
    : Rectangle(topLeft, side, side) {}

void Square::setSide(double s) {
    if (s > 0) {
        width_ = s;
        height_ = s;
        valid_ = true;
    } else {
        valid_ = false;
    }
}

// Triangle
Triangle::Triangle(const Point& p1, const Point& p2, const Point& p3)
    : p1_(p1), p2_(p2), p3_(p3) {
    side1_ = p1.distanceTo(p2);
    side2_ = p2.distanceTo(p3);
    side3_ = p3.distanceTo(p1);

    // Check triangle inequality
    if (side1_ + side2_ <= side3_ ||
        side2_ + side3_ <= side1_ ||
        side3_ + side1_ <= side2_) {
        valid_ = false;
    }
}

double Triangle::area() const {
    if (!valid_) return 0;
    // Heron's formula
    double s = (side1_ + side2_ + side3_) / 2;
    return std::sqrt(s * (s - side1_) * (s - side2_) * (s - side3_));
}

double Triangle::perimeter() const {
    if (!valid_) return 0;
    return side1_ + side2_ + side3_;
}

bool Triangle::isEquilateral() const {
    if (!valid_) return false;
    const double epsilon = 1e-9;
    return std::abs(side1_ - side2_) < epsilon &&
           std::abs(side2_ - side3_) < epsilon;
}

bool Triangle::isIsosceles() const {
    if (!valid_) return false;
    const double epsilon = 1e-9;
    return std::abs(side1_ - side2_) < epsilon ||
           std::abs(side2_ - side3_) < epsilon ||
           std::abs(side3_ - side1_) < epsilon;
}

bool Triangle::isRight() const {
    if (!valid_) return false;
    const double epsilon = 1e-9;
    // Sort sides
    double sides[3] = {side1_, side2_, side3_};
    std::sort(sides, sides + 3);
    // Check Pythagorean theorem
    return std::abs(sides[0] * sides[0] + sides[1] * sides[1] -
                    sides[2] * sides[2]) < epsilon;
}

// DrawableCircle
DrawableCircle::DrawableCircle(const Point& center, double radius, const std::string& color)
    : Circle(center, radius), color_(color) {}

void DrawableCircle::draw() const {
    // Placeholder for actual drawing
}

void DrawableCircle::setColor(const std::string& color) {
    color_ = color;
}

void DrawableCircle::scale(double factor) {
    if (factor > 0) {
        setRadius(radius() * factor);
    }
}

void DrawableCircle::translate(double dx, double dy) {
    Point newCenter(center().x() + dx, center().y() + dy);
    // Note: Would need setter for center_ in real implementation
}

// ShapeContainer
void ShapeContainer::addShape(std::shared_ptr<Shape> shape) {
    if (shape && shape->isValid()) {
        shapes_.push_back(shape);
    }
}

void ShapeContainer::removeShape(size_t index) {
    if (index < shapes_.size()) {
        shapes_.erase(shapes_.begin() + index);
    }
}

double ShapeContainer::totalArea() const {
    double total = 0;
    for (const auto& shape : shapes_) {
        total += shape->area();
    }
    return total;
}

double ShapeContainer::totalPerimeter() const {
    double total = 0;
    for (const auto& shape : shapes_) {
        total += shape->perimeter();
    }
    return total;
}

std::shared_ptr<Shape> ShapeContainer::getShape(size_t index) const {
    if (index >= shapes_.size()) {
        return nullptr;
    }
    return shapes_[index];
}

std::vector<std::string> ShapeContainer::listShapes() const {
    std::vector<std::string> names;
    for (const auto& shape : shapes_) {
        names.push_back(shape->describe());
    }
    return names;
}

}  // namespace geometry
