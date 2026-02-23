#ifndef SHAPE_H
#define SHAPE_H

#include <string>
#include <vector>
#include <memory>

namespace geometry {

// Abstract base class - Shape
class Shape {
public:
    virtual ~Shape() = default;

    // Pure virtual functions
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual std::string name() const = 0;

    // Virtual function with default implementation
    virtual std::string describe() const;

    // Non-virtual function
    bool isValid() const { return valid_; }

protected:
    bool valid_ = true;
};

// Interface for drawable objects
class IDrawable {
public:
    virtual ~IDrawable() = default;
    virtual void draw() const = 0;
    virtual void setColor(const std::string& color) = 0;
};

// Interface for transformable objects
class ITransformable {
public:
    virtual ~ITransformable() = default;
    virtual void scale(double factor) = 0;
    virtual void translate(double dx, double dy) = 0;
};

// Point class for composition
class Point {
public:
    Point(double x = 0, double y = 0) : x_(x), y_(y) {}

    double x() const { return x_; }
    double y() const { return y_; }
    void setX(double x) { x_ = x; }
    void setY(double y) { y_ = y; }

    double distanceTo(const Point& other) const;

private:
    double x_;
    double y_;
};

// Circle - single inheritance from Shape
class Circle : public Shape {
public:
    Circle(const Point& center, double radius);

    double area() const override;
    double perimeter() const override;
    std::string name() const override { return "Circle"; }

    Point center() const { return center_; }
    double radius() const { return radius_; }
    void setRadius(double r);

private:
    Point center_;  // Composition
    double radius_;
};

// Rectangle - single inheritance from Shape
class Rectangle : public Shape {
public:
    Rectangle(const Point& topLeft, double width, double height);

    double area() const override;
    double perimeter() const override;
    std::string name() const override { return "Rectangle"; }

    double width() const { return width_; }
    double height() const { return height_; }
    double diagonal() const;

protected:
    Point topLeft_;
    double width_;
    double height_;
};

// Square - inheritance from Rectangle
class Square : public Rectangle {
public:
    explicit Square(const Point& topLeft, double side);

    std::string name() const override { return "Square"; }

    double side() const { return width_; }
    void setSide(double s);
};

// Triangle - single inheritance from Shape
class Triangle : public Shape {
public:
    Triangle(const Point& p1, const Point& p2, const Point& p3);

    double area() const override;
    double perimeter() const override;
    std::string name() const override { return "Triangle"; }

    bool isEquilateral() const;
    bool isIsosceles() const;
    bool isRight() const;

private:
    Point p1_, p2_, p3_;
    double side1_, side2_, side3_;
};

// DrawableCircle - multiple inheritance
class DrawableCircle : public Circle, public IDrawable, public ITransformable {
public:
    DrawableCircle(const Point& center, double radius, const std::string& color = "black");

    // IDrawable
    void draw() const override;
    void setColor(const std::string& color) override;

    // ITransformable
    void scale(double factor) override;
    void translate(double dx, double dy) override;

    std::string color() const { return color_; }

private:
    std::string color_;
};

// ShapeContainer - aggregation of shapes
class ShapeContainer {
public:
    void addShape(std::shared_ptr<Shape> shape);
    void removeShape(size_t index);

    double totalArea() const;
    double totalPerimeter() const;

    size_t count() const { return shapes_.size(); }
    std::shared_ptr<Shape> getShape(size_t index) const;

    std::vector<std::string> listShapes() const;

private:
    std::vector<std::shared_ptr<Shape>> shapes_;  // Aggregation
};

}  // namespace geometry

#endif  // SHAPE_H
