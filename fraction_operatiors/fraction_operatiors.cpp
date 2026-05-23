#include <iostream>
#include <numeric>  // std::gcd
using namespace std;

class Fraction
{
private:
    int numerator_;
    int denominator_;

    void reduce()
    {
        if (denominator_ < 0)
        {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
        int g = std::gcd(numerator_, denominator_);
        numerator_ /= g;
        denominator_ /= g;
    }

public:
    Fraction(int numerator, int denominator)
        : numerator_(numerator), denominator_(denominator)
    {
        reduce();
    }

    void print() const
    {
        std::cout << numerator_ << '/' << denominator_;
    }

    // ── Операторы сравнения (из задачи 1) ──────────────────────────────────

    bool operator==(const Fraction& other) const
    {
        return numerator_ * other.denominator_ == other.numerator_ * denominator_;
    }

    bool operator<(const Fraction& other) const
    {
        return numerator_ * other.denominator_ < other.numerator_ * denominator_;
    }

    bool operator!=(const Fraction& other) const { return !(*this == other); }
    bool operator>(const Fraction& other) const { return other < *this; }
    bool operator<=(const Fraction& other) const { return !(other < *this); }
    bool operator>=(const Fraction& other) const { return !(*this < other); }

    // ── Арифметика ──────────────────────────────────────────────────────────

    Fraction operator+(const Fraction& other) const
    {
        return Fraction(
            numerator_ * other.denominator_ + other.numerator_ * denominator_,
            denominator_ * other.denominator_
        );
    }

    Fraction operator-(const Fraction& other) const
    {
        return Fraction(
            numerator_ * other.denominator_ - other.numerator_ * denominator_,
            denominator_ * other.denominator_
        );
    }

    Fraction operator*(const Fraction& other) const
    {
        return Fraction(
            numerator_ * other.numerator_,
            denominator_ * other.denominator_
        );
    }

    Fraction operator/(const Fraction& other) const
    {
        return Fraction(
            numerator_ * other.denominator_,
            denominator_ * other.numerator_
        );
    }

    // ── Унарный минус ───────────────────────────────────────────────────────

    Fraction operator-() const
    {
        return Fraction(-numerator_, denominator_);
    }

    // ── Инкремент ───────────────────────────────────────────────────────────

    Fraction& operator++()          // префиксный
    {
        numerator_ += denominator_;
        reduce();
        return *this;
    }

    Fraction operator++(int)        // постфиксный
    {
        Fraction old = *this;
        numerator_ += denominator_;
        reduce();
        return old;
    }

    // ── Декремент ───────────────────────────────────────────────────────────

    Fraction& operator--()          // префиксный
    {
        numerator_ -= denominator_;
        reduce();
        return *this;
    }

    Fraction operator--(int)        // постфиксный
    {
        Fraction old = *this;
        numerator_ -= denominator_;
        reduce();
        return old;
    }
};

int main()
{
    int n1, d1, n2, d2;

    std::cout << "Введите числитель дроби 1: ";
    std::cin >> n1;
    std::cout << "Введите знаменатель дроби 1: ";
    std::cin >> d1;
    std::cout << "Введите числитель дроби 2: ";
    std::cin >> n2;
    std::cout << "Введите знаменатель дроби 2: ";
    std::cin >> d2;

    Fraction f1(n1, d1);
    Fraction f2(n2, d2);

    // Сложение
    f1.print(); std::cout << " + "; f2.print(); std::cout << " = ";
    (f1 + f2).print(); std::cout << '\n';

    // Вычитание
    f1.print(); std::cout << " - "; f2.print(); std::cout << " = ";
    (f1 - f2).print(); std::cout << '\n';

    // Умножение
    f1.print(); std::cout << " * "; f2.print(); std::cout << " = ";
    (f1 * f2).print(); std::cout << '\n';

    // Деление
    f1.print(); std::cout << " / "; f2.print(); std::cout << " = ";
    (f1 / f2).print(); std::cout << '\n';

    // Префиксный инкремент: f1 меняется ДО использования в выражении
    std::cout << "++"; f1.print(); std::cout << " * "; f2.print(); std::cout << " = ";
    (++f1 * f2).print(); std::cout << '\n';
    std::cout << "Значение дроби 1 = "; f1.print(); std::cout << '\n';

    // Постфиксный декремент: в выражение идёт старое значение f1, затем f1 уменьшается
    f1.print(); std::cout << "-- * "; f2.print(); std::cout << " = ";
    (f1-- * f2).print(); std::cout << '\n';
    std::cout << "Значение дроби 1 = "; f1.print(); std::cout << '\n';

    return 0;
}