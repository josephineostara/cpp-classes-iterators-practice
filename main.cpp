#include <iostream>
#include <vector>
#include <stdexcept>
#include <chrono>
#include <cmath>

//Exercise 1
class StopWatch {
public:
    StopWatch() { start(); }

    void start() {
        running_ = true;
        start_ = clock_t::now();
    }

    void stop() {
        if (running_) {
            end_ = clock_t::now();
            running_ = false;
        }
    }

    double get_time() const {
        if (running_) {
            auto now = clock_t::now();
            return std::chrono::duration<double>(now - start_).count();
        }
        else {
            return std::chrono::duration<double>(end_ - start_).count();
        }
    }

private:
    using clock_t = std::chrono::steady_clock;
    clock_t::time_point start_{};
    clock_t::time_point end_{};
    bool running_{ true };
};

//Exercise 2
class QuadraticEquation {
public:
    QuadraticEquation(double a, double b, double c) : a_(a), b_(b), c_(c) {
        validate_or_throw();
    }

    double a() const { return a_; }
    double b() const { return b_; }
    double c() const { return c_; }

    void set_a(double a) { a_ = a; validate_or_throw(); }
    void set_b(double b) { b_ = b; validate_or_throw(); }
    void set_c(double c) { c_ = c; validate_or_throw(); }

    bool is_quadratic() const { return a_ != 0.0; }

    double get_discriminant() const {
        if (!is_quadratic()) {
            return b_ * b_ - 4.0 * a_ * c_;
        }
        return b_ * b_ - 4.0 * a_ * c_;
    }

    bool has_real_solution() const {
        if (is_quadratic()) {
            return get_discriminant() >= 0.0;
        }
        else {
            return b_ != 0.0;
        }
    }

    bool has_duplicated_solution() const {
        return is_quadratic() && std::abs(get_discriminant()) == 0.0;
    }

    double get_solution1() const {
        if (!has_real_solution()) {
            throw std::invalid_argument("No real solutions.");
        }
        if (!is_quadratic()) {
            return -c_ / b_;
        }
        double disc = get_discriminant();
        double s = std::sqrt(disc);
        return (-b_ + s) / (2.0 * a_);
    }

    double get_solution2() const {
        if (!has_real_solution()) {
            throw std::invalid_argument("No real solutions.");
        }
        if (!is_quadratic()) {
            return -c_ / b_;
        }
        double disc = get_discriminant();
        double s = std::sqrt(disc);
        return (-b_ - s) / (2.0 * a_);
    }

private:
    void validate_or_throw() const {
        if (a_ == 0.0 && b_ == 0.0) {
            throw std::invalid_argument("Invalid coefficients: not a valid solvable equation.");
        }
        if (a_ != 0.0) {
            if (get_discriminant() < 0.0) {
                throw std::invalid_argument("No real quadratic solutions (discriminant < 0).");
            }
        }
    }

    double a_{ 0.0 }, b_{ 0.0 }, c_{ 0.0 };
};

//Exercise 3
class IntVector; 

class IntVectIt {
public:
    IntVectIt(IntVector* owner, std::size_t idx) : owner_(owner), idx_(idx) {}

    int& operator*();

    IntVectIt& operator++() {
        ++idx_;
        return *this;
    }

    bool operator==(const IntVectIt& other) const {
        return owner_ == other.owner_ && idx_ == other.idx_;
    }
    bool operator!=(const IntVectIt& other) const {
        return !(*this == other);
    }

private:
    IntVector* owner_{ nullptr };
    std::size_t idx_{ 0 };
};

class IntVector {
public:
    std::size_t size() const { return data_.size(); }

    int& operator[](int i) { return data_.at(static_cast<std::size_t>(i)); }
    const int& operator[](int i) const { return data_.at(static_cast<std::size_t>(i)); }

    int& operator()(int i) { return data_.at(static_cast<std::size_t>(i)); }
    const int& operator()(int i) const { return data_.at(static_cast<std::size_t>(i)); }

    void push(int v) { data_.push_back(v); }

    IntVectIt begin() { return IntVectIt(this, 0); }
    IntVectIt end() { return IntVectIt(this, data_.size()); }

    friend std::ostream& operator<<(std::ostream& os, const IntVector& v) {
        os << "[";
        for (std::size_t i = 0; i < v.data_.size(); ++i) {
            if (i) os << ", ";
            os << v.data_[i];
        }
        os << "]";
        return os;
    }

private:
    friend class IntVectIt;
    std::vector<int> data_;
};

inline int& IntVectIt::operator*() {
    return owner_->data_.at(idx_);
}

//Exercise 4
struct Point {
    double x{ 0.0 };
    double y{ 0.0 };

    friend Point operator+(const Point& a, const Point& b) {
        return { a.x + b.x, a.y + b.y };
    }
    friend Point operator*(const Point& a, const Point& b) {
        return { a.x * b.x, a.y * b.y };
    }

    friend Point operator*(const Point& p, double s) {
        return { p.x * s, p.y * s };
    }
    friend Point operator*(double s, const Point& p) {
        return { p.x * s, p.y * s };
    }

    friend bool operator==(const Point& a, const Point& b) {
        return a.x == b.x && a.y == b.y;
    }
    friend bool operator!=(const Point& a, const Point& b) {
        return !(a == b);
    }
};


int main() {
    std::cout << "Exercise 1: StopWatch\n";
    StopWatch sw;
    for (volatile int i = 0; i < 1000000; ++i) {}
    sw.stop();
    std::cout << "Elapsed seconds: " << sw.get_time() << "\n\n";

    std::cout << "Exercise 2: QuadraticEquation\n";
    try {
        QuadraticEquation q1(1.0, -3.0, 2.0); 
        std::cout << "Solutions: " << q1.get_solution1() << ", " << q1.get_solution2() << "\n";
        QuadraticEquation q2(0.0, 2.0, -4.0); 
        std::cout << "Linear solution: " << q2.get_solution1() << "\n";
       
    }
    catch (const std::invalid_argument& e) {
        std::cout << "QuadraticEquation error: " << e.what() << "\n";
    }
    std::cout << "\n";

    std::cout << "Exercise 3: IntVector & Iterator\n";
    IntVector v;
    v.push(10);
    v.push(20);
    v.push(30);
    std::cout << "v = " << v << "\n";
    std::cout << "v[1] = " << v[1] << ", v(2) = " << v(2) << "\n";
    std::cout << "Iterating: ";
    for (auto it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n\n";

    std::cout << "Exercise 4: Point operators\n";
    Point p1{ 2.0, 3.0 }, p2{ 4.0, 5.0 };
    Point psum = p1 + p2;
    Point pmul = p1 * p2;
    Point psc1 = p1 * 2.0; 
    Point psc2 = 0.5 * p2;
    std::cout << "p1+p2 = (" << psum.x << ", " << psum.y << ")\n";
    std::cout << "p1*p2 = (" << pmul.x << ", " << pmul.y << ")\n";
    std::cout << "p1*2  = (" << psc1.x << ", " << psc1.y << ")\n";
    std::cout << "0.5*p2= (" << psc2.x << ", " << psc2.y << ")\n";
    std::cout << "p1==p2? " << (p1 == p2 ? "true" : "false") << "\n";

    return 0;
}
