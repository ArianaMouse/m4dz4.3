#include <iostream>
#include <string>

class Figure {
protected:
    std::string name{};
    int sides_count = 0;

    Figure(const std::string& figure_name, int sides) : name(figure_name), sides_count(sides) {}

public:
    void print_info() const {
        std::cout << name << ":\n";

        if (check() == true) {
            std::cout << "Правильная" << "\n";
        }
        else {
            std::cout << "Неправильная" << "\n";
        }
        
        std::cout << "Количество сторон: " << sides_count << "\n";
    }

    virtual bool check() const { //virtual помогает наследникам обращается к функции правильно.
        return sides_count == 0;
    }

    std::string get_name() const {
        return name;
    }

    int get_sides_count() const {
        return sides_count;
    }
};

//Для вывода фигуры. Иначе не выводилась...
class BasicFigure : public Figure {
public:
    BasicFigure() : Figure("Фигура", 0) {}
};

//Была добавлена функция "bool check() const", для проверки "Правильности" или её отсутствия. 

//Треугольник.
class Triangle : public Figure {
protected:
    //Стороны.
    double a;
    double b;
    double c;

    //Углы.
    double A;
    double B;
    double C;

public:
    Triangle(double a, double b, double c, double A, double B, double C, const std::string& name)
        : Figure(name, 3), a(a), b(b), c(c), A(A), B(B), C(C) {}

    //Вывод всех треугольчиков.
    void print_info() const {
        Figure::print_info();
        std::cout << "Стороны: a = " << a << " b = " << b << " c = " << c << "\n";
        std::cout << "Углы: A = " << A << " B = " << B << " C = " << C << "\n\n";
    }

    bool check() const {
        const double EPSILON = 0.0001;
        return std::abs(A + B + C - 180) < EPSILON;
    }
}; 

//Прямой треугльник. 90.
class RightTriangle : public Triangle {
public:
    RightTriangle(double a, double b, double c, double A, double B)
        : Triangle(a, b, c, A, B, 90, "Прямоугольный треугольник") {}

    bool check() const {
        const double EPSILON = 0.0001;
        return Triangle::check() && std::abs(C - 90) < EPSILON;
    }
};

//Треугольник бедренник. a = c.
class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(double a, double b, double A, double B)
        : Triangle(a, b, a, A, B, A, "Равнобедренный треугольник") {}

    bool check() const {
        const double EPSILON = 0.0001;
        return Triangle::check() &&
            std::abs(a - c) < EPSILON &&
            std::abs(A - C) < EPSILON;
    }
};

//Треугольник одинаково-сторонник. a = b = c.
class EquilateralTriangle : public Triangle {
public:
    EquilateralTriangle(double side)
        : Triangle(side, side, side, 60, 60, 60, "Равносторонний треугольник") {
    }

    bool check() const {
        const double EPSILON = 0.0001;
        return Triangle::check() &&
            std::abs(a - b) < EPSILON &&
            std::abs(b - c) < EPSILON &&
            std::abs(A - 60) < EPSILON &&
            std::abs(B - 60) < EPSILON &&
            std::abs(C - 60) < EPSILON;
    }
};

//Четырёхугольник.
class Quadrilateral : public Figure {
protected:
    double a;
    double b;
    double c;
    double d;
    double A;
    double B;
    double C;
    double D;

public:
    Quadrilateral(double a, double b, double c, double d, double A, double B, double C, double D, const std::string& name)
        : Figure(name, 4), a(a), b(b), c(c), d(d), A(A), B(B), C(C), D(D) {}

    void print_info() const {
        Figure::print_info();
        std::cout << "Стороны: a = " << a << " b = " << b << " c = " << c << " d = " << d << "\n";
        std::cout << "Углы: A = " << A << " B = " << B << " C = " << C << " D = " << D << "\n\n";
    }

    bool check() const {
        const double EPSILON = 0.0001;
        return std::abs(A + B + C + D - 360) < EPSILON;
    }
};

//Параллелограмм.
class Parallelogram : public Quadrilateral {
public:
    Parallelogram(double a, double b, double A, double B)
        : Quadrilateral(a, b, a, b, A, B, A, B, "Параллелограмм") {}

    bool check() const {
        const double EPSILON = 0.0001;
        return Quadrilateral::check() &&
            std::abs(a - c) < EPSILON &&
            std::abs(b - d) < EPSILON &&
            std::abs(A - C) < EPSILON &&
            std::abs(B - D) < EPSILON;
    }
};

//Прямоугольник.
class Rectangle : public Parallelogram {
public:
    Rectangle(double a, double b)
        : Parallelogram(a, b, 90, 90) {
        name = "Прямоугольник";
    }

    bool check() const {
        const double EPSILON = 0.0001;
        return Parallelogram::check() &&
            std::abs(A - 90) < EPSILON &&
            std::abs(B - 90) < EPSILON &&
            std::abs(C - 90) < EPSILON &&
            std::abs(D - 90) < EPSILON;
    }
};

//Ромб.
class Rhombus : public Parallelogram {
public:
    Rhombus(double side, double A, double B)
        : Parallelogram(side, side, A, B) {
        name = "Ромб";
    }

    bool check() const {
        const double EPSILON = 0.0001;
        return Parallelogram::check() &&
            std::abs(a - b) < EPSILON &&
            std::abs(b - c) < EPSILON &&
            std::abs(c - d) < EPSILON;
    }
};

//Квадрат.
class Square : public Rectangle {
public:
    Square(double side)
        : Rectangle(side, side) {
        name = "Квадрат";
    }

    bool check() const {
        const double EPSILON = 0.0001;
        return Rectangle::check() &&
            std::abs(a - b) < EPSILON &&
            std::abs(b - c) < EPSILON &&
            std::abs(c - d) < EPSILON;
    }
};

//Вывод информации.
void print_info(const Figure& figure) {
    figure.print_info();
}

void print_info(const Triangle& triangle) {
    triangle.print_info();
}

void print_info(const Quadrilateral& quadrilateral) {
    quadrilateral.print_info();
}

int main() {
    setlocale(LC_ALL, "Rus");

    //Воплощение фигур в жизнь.
    BasicFigure figure;
    Triangle triangle(10, 20, 30, 50, 60, 70, "Треугольник");
    RightTriangle rightTriangle(10, 20, 30, 50, 60);
    IsoscelesTriangle isoscelesTriangle(5, 6, 50, 80);
    EquilateralTriangle equilateralTriangle(4);
    Quadrilateral quadrilateral(2, 3, 4, 5, 80, 100, 90, 90, "Четырехугольник");
    Parallelogram parallelogram(4, 6, 60, 120);
    Rectangle rectangle(4, 6);
    Rhombus rhombus(5, 60, 120);
    Square square(4);

    std::cout << "Информация о фигурах:\n\n";

    print_info(figure);
    std::cout << "\n";
    print_info(triangle);
    print_info(rightTriangle);
    print_info(isoscelesTriangle);
    print_info(equilateralTriangle);
    print_info(quadrilateral);
    print_info(parallelogram);
    print_info(rectangle);
    print_info(rhombus);
    print_info(square);

    return 0;
}