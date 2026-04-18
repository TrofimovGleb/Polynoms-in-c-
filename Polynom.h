#include <unordered_set>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <climits>
#include <vector>
#include <deque>
#include <queue>
#include <string>
#include <set>
#include <cmath>
#include <tuple>
#include <map>
#include <random>
#include <bitset>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <cstdint>

#include "Monom.h"

struct Polynom {
    std::vector<Monom> monoms;

    Polynom() = default;

    explicit Polynom(const std::string& str) {
        parse_string(str);
    }

    void parse_string(const std::string& str) {
        std::string current;
        bool expect_sign_or_monom = true;

        for (size_t i = 0; i < str.size(); ++i) {
            char c = str[i];

            if (c == '+' || c == '-') {
                if (!current.empty()) {
                    monoms.push_back(Monom::from_string(current));
                    current.clear();
                }
                current += c;
                expect_sign_or_monom = false;
            } else if (c == ' ') {
                continue;
            } else {
                if (expect_sign_or_monom && current.empty() && c != '+' && c != '-') {
                    current += '+';
                }
                current += c;
                expect_sign_or_monom = false;
            }
        }

        if (!current.empty()) {
            monoms.push_back(Monom::from_string(current));
        }
    }
    Polynom derivative(char var, unsigned int n = 1) const {
        if (n == 0) return *this;

        Polynom result;
        for (const Monom& m : monoms) {
            Monom derived = m.derivative(var, n);
            if (std::abs(derived.coefficient) > 1e-10) {
                result.monoms.push_back(derived);
            }
        }

        result.simplify();
        return result;
    }
    void simplify() {
        std::map<std::vector<int>, double> terms;

        for (const Monom& m : monoms) {
            terms[m.degrees] += m.coefficient;
        }

        monoms.clear();
        for (const auto& [degrees, coeff] : terms) {
            if (std::abs(coeff) > 1e-10) {
                Monom m;
                m.degrees = degrees;
                m.coefficient = coeff;
                monoms.push_back(m);
            }
        }
        std::sort(monoms.begin(), monoms.end(), [](const Monom& a, const Monom& b) {
            int sum_a = std::accumulate(a.degrees.begin(), a.degrees.end(), 0);
            int sum_b = std::accumulate(b.degrees.begin(), b.degrees.end(), 0);
            if (sum_a != sum_b) return sum_a > sum_b;
            return a.degrees > b.degrees;
        });
    }
    // Сложение
    Polynom add(const Polynom& other) const {
        Polynom result = *this;
        result.monoms.insert(result.monoms.end(), other.monoms.begin(), other.monoms.end());
        result.simplify();
        return result;
    }

    // Умножение
    Polynom multiply(const Polynom& other) const {
        Polynom result;
        for (const Monom& m1 : this->monoms) {
            for (const Monom& m2 : other.monoms) {
                result.monoms.push_back(m1.multiply(m2));
            }
        }
        result.simplify();
        return result;
    }

    // Деление(только для одной переменной)

    std::pair<Polynom, Polynom> divide(const Polynom& divisor) const {
        // Случай 1: деление на константу
        if (divisor.monoms.size() == 1 && divisor.monoms[0].is_constant()) {
            double divisor_coeff = divisor.monoms[0].coefficient;
            if (std::abs(divisor_coeff) < 1e-10) {
                throw std::invalid_argument("Division by zero");
            }

            Polynom quotient;
            for (const Monom& m : monoms) {
                Monom new_m = m;
                new_m.coefficient /= divisor_coeff;
                quotient.monoms.push_back(new_m);
            }
            return {quotient, Polynom()}; // Остаток нулевой
        }

        // Случай 2: деление полиномов
        char dividend_var, divisor_var;
        if (!is_single_variable(&dividend_var) || !divisor.is_single_variable(&divisor_var)) {
            throw std::invalid_argument("Division only supported for single-variable polynomials");
        }

        if (dividend_var != divisor_var) {
            throw std::invalid_argument("Cannot divide polynomials of different variables");
        }

        Polynom remainder = *this;
        Polynom quotient;

        // Упорядочиваем мономы по убыванию степени
        auto monom_compare = [dividend_var](const Monom& a, const Monom& b) {
            return a.degrees[dividend_var-'a'] > b.degrees[dividend_var-'a'];
        };

        std::sort(remainder.monoms.begin(), remainder.monoms.end(), monom_compare);
        Polynom sorted_divisor = divisor;
        std::sort(sorted_divisor.monoms.begin(), sorted_divisor.monoms.end(), monom_compare);

        const Monom& leading_divisor = sorted_divisor.monoms[0];

        while (!remainder.monoms.empty()) {
            const Monom& leading_remainder = remainder.monoms[0];
            int rem_deg = leading_remainder.degrees[dividend_var-'a'];
            int div_deg = leading_divisor.degrees[dividend_var-'a'];

            if (rem_deg < div_deg) break;

            // Вычисляем коэффициент и степень для деления
            double coeff = leading_remainder.coefficient / leading_divisor.coefficient;
            int deg_diff = rem_deg - div_deg;

            // Создаем моном частного
            Monom term;
            term.coefficient = coeff;
            term.degrees[dividend_var-'a'] = deg_diff;
            quotient.monoms.push_back(term);

            // Умножаем и вычитаем
            Polynom temp;
            temp.monoms.push_back(term);
            Polynom to_subtract = sorted_divisor.multiply(temp);
            remainder = remainder.add(to_subtract.negate());

            // Удаляем нулевые мономы
            remainder.monoms.erase(
                    std::remove_if(remainder.monoms.begin(), remainder.monoms.end(),
                                   [](const Monom& m) { return std::abs(m.coefficient) < 1e-10; }),
                    remainder.monoms.end());

            std::sort(remainder.monoms.begin(), remainder.monoms.end(), monom_compare);
        }

        return {quotient, remainder};
    }

    char get_main_variable() const {
        char var = 0;
        for (const Monom& m : monoms) {
            for (int i = 0; i < 26; ++i) {
                if (m.degrees[i] != 0) {
                    if (var == 0) {
                        var = 'a' + i;
                    } else if ('a' + i != var) {
                        throw std::runtime_error("Polynomial has multiple variables");
                    }
                }
            }
        }
        return var;
    }

    bool is_single_variable(char* var = nullptr) const {
        char found_var = 0;
        for (const Monom& m : monoms) {
            for (int i = 0; i < 26; ++i) {
                if (m.degrees[i] != 0) {
                    if (found_var == 0) found_var = 'a' + i;
                    else if (found_var != 'a' + i) return false;
                }
            }
        }
        if (var) *var = found_var;
        return true;
    }

    Polynom negate() const {
        Polynom result = *this;
        for (Monom& m : result.monoms) {
            m.coefficient *= -1;
        }
        return result;
    }

    std::string to_string() const {
        if (monoms.empty()) return "0";

        std::stringstream ss;
        bool first = true;

        for (const Monom& m : monoms) {
            std::string monom_str = m.to_string();

            if (!first) {
                if (m.coefficient > 0) {
                    ss << "+";
                }
            }
            ss << monom_str;
            first = false;
        }

        return ss.str();
    }
    double evaluate(const std::map<char, double>& variables) const {
        double result = 0.0;

        for (const Monom& m : monoms) {
            double term_value = m.coefficient;

            for (int i = 0; i < 26; ++i) {
                if (m.degrees[i] != 0) {
                    char var = 'a' + i;
                    auto it = variables.find(var);
                    if (it == variables.end()) {
                        throw std::invalid_argument("Missing value for variable " + std::string(1, var));
                    }
                    term_value *= std::pow(it->second, m.degrees[i]);
                }
            }

            result += term_value;
        }

        return result;
    }

    bool equals(const Polynom& other, double epsilon = 1e-10) const {
        Polynom p1 = *this;
        Polynom p2 = other;
        p1.simplify();
        p2.simplify();

        if (p1.monoms.size() != p2.monoms.size()) {
            return false;
        }

        auto monom_compare = [](const Monom& a, const Monom& b) {
            return a.degrees < b.degrees;
        };

        std::sort(p1.monoms.begin(), p1.monoms.end(), monom_compare);
        std::sort(p2.monoms.begin(), p2.monoms.end(), monom_compare);

        for (size_t i = 0; i < p1.monoms.size(); ++i) {
            if (p1.monoms[i].degrees != p2.monoms[i].degrees) {
                return false;
            }

            if (std::abs(p1.monoms[i].coefficient - p2.monoms[i].coefficient) > epsilon) {
                return false;
            }
        }

        return true;
    }
    //поиск делителей числа n
    static std::set<int> find_divisors(int n) {
        n = std::abs(n);
        std::set<int> divisors;
        if (n == 0) return divisors;

        divisors.insert(1);
        divisors.insert(n);

        for (int i = 2; i * i <= n; ++i) {
            if (n % i == 0) {
                divisors.insert(i);
                divisors.insert(n / i);
            }
        }

        return divisors;
    }

    //поиск всех целых делителей многочлена
    std::vector<int> find_integer_roots() {
        simplify();
        // Проверка, что полином от одной переменной
        if (!is_single_variable()) {
            throw std::invalid_argument("Finding roots is only supported for single-variable polynomials");
        }
        if (monoms.empty()) {
            throw std::invalid_argument("Zero polynomial has infinite roots");
        }

        char var = get_main_variable();

        double free_term = 0.0;
        int max_degree = 0;
        double leading_coeff = 0.0;

        for (const Monom& m : monoms) {
            int degree = m.degrees[var - 'a'];
            if (degree == 0) {
                free_term = m.coefficient;
            }
            if (degree > max_degree) {
                max_degree = degree;
                leading_coeff = m.coefficient;
            }
        }

        // Проверяем, что коэффициенты целые
        if (std::abs(std::round(leading_coeff) - leading_coeff) > 1e-8 ||
            std::abs(std::round(free_term) - free_term) > 1e-8) {
            throw std::invalid_argument("Integer roots can only be found for polynomials with integer coefficients");
        }

        int a0 = static_cast<int>(std::round(free_term));
        int an = static_cast<int>(std::round(leading_coeff));

        // Находим все делители свободного члена и старшего коэффициента
        std::set<int> p_divisors = find_divisors(a0);
        std::set<int> q_divisors = find_divisors(an);

        // Генерируем возможные корни по теореме о рациональных корнях
        std::set<int> possible_roots;
        for (int p : p_divisors) {
            for (int q : q_divisors) {
                if (q != 0 && p % q == 0) {
                    int root = p / q;
                    possible_roots.insert(root);
                    possible_roots.insert(-root);
                }
            }
        }

        // чек корней
        std::vector<int> roots;
        for (int root : possible_roots) {
            std::map<char, double> vars = {{var, static_cast<double>(root)}};
            if (std::abs(evaluate(vars)) < 1e-8) {
                roots.push_back(root);
            }
        }

        std::sort(roots.begin(), roots.end());
        return roots;
    }
};