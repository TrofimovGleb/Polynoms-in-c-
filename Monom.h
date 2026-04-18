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

std::string alph = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

struct Monom {
    std::vector<int> degrees; // Степени переменных (a-z)
    double coefficient;       // Коэффициент перед мономом
    bool is_positive;

    Monom() : degrees(26, 0), coefficient(1.0), is_positive(true) {}

    Monom multiply(const Monom& other) const {
        Monom result;
        result.coefficient = this->coefficient * other.coefficient;
        for (int i = 0; i < 26; ++i) {
            result.degrees[i] = this->degrees[i] + other.degrees[i];
        }
        return result;
    }

    static Monom from_string(const std::string& str) {
        std::set<char> sm;
        int cnnt = 0;
        for(auto i: str){
            if(!count(alph.begin(), alph.end(), i)) continue;
            sm.insert(i);
            cnnt++;
        }
        if(sm.size() != cnnt) {
            throw std::invalid_argument("Repeated symbols in monom");
        }
        Monom monom;
        size_t i = 0;

        bool has_explicit_coeff = false;
        double sign = 1.0;
        double coeff = 1.0;

        if (!str.empty()) {
            if (str[0] == '-') {
                sign = -1.0;
                i = 1;
            } else if (str[0] == '+') {
                sign = 1.0;
                i = 1;
            }
        }

        if (i < str.size() && isdigit(str[i])) {
            size_t coeff_end = i;
            while (coeff_end < str.size() && (isdigit(str[coeff_end]) || str[coeff_end] == '.')) {
                coeff_end++;
            }

            try {
                coeff = std::stod(str.substr(i, coeff_end - i));
                has_explicit_coeff = true;
                i = coeff_end;

                if (i < str.size() && str[i] == '*') {
                    i++;
                }
            } catch (...) {
                throw std::invalid_argument("Invalid coefficient in monom: " + str);
            }
        }

        monom.coefficient = sign * coeff;

        while (i < str.size()) {
            // Пропускаем '*' между переменными
            if (str[i] == '*') {
                i++;
                continue;
            }

            if (i < str.size() && isalpha(str[i])) {
                char var = tolower(str[i]);
                if (var < 'a' || var > 'z') {
                    throw std::invalid_argument("Invalid variable name: " + std::string(1, var));
                }
                int var_index = var - 'a';
                i++;

                if (i < str.size() && str[i] == '^') {
                    i++;
                    int degree = 0;
                    while (i < str.size() && isdigit(str[i])) {
                        degree = degree * 10 + (str[i] - '0');
                        i++;
                    }
                    monom.degrees[var_index] += degree;
                } else {
                    monom.degrees[var_index] += 1;
                }
            } else if (!has_explicit_coeff && i < str.size()) {
                throw std::invalid_argument("Unexpected character in monom: " + str.substr(i));
            }
        }

        return monom;
    }
    bool is_constant() const {
        return std::all_of(degrees.begin(), degrees.end(), [](int d) { return d == 0; });
    }
    std::string to_string() const {
        std::string result;

        bool has_variables = false;
        for (int d : degrees) {
            if (d != 0) {
                has_variables = true;
                break;
            }
        }

        if (coefficient != 1.0 || !has_variables) {
            if (std::fabs(coefficient - std::round(coefficient)) < 1e-9) {
                result += std::to_string(static_cast<int>(std::round(coefficient)));
            } else {
                result += std::to_string(coefficient);
            }

            if (has_variables) {
                result += "*";
            }
        }

        for (int i = 0; i < 26; ++i) {
            if (degrees[i] != 0) {
                result += static_cast<char>('a' + i);
                if (degrees[i] != 1) {
                    result += "^" + std::to_string(degrees[i]);
                }

                bool has_next = false;
                for (int j = i + 1; j < 26; ++j) {
                    if (degrees[j] != 0) {
                        has_next = true;
                        break;
                    }
                }

                if (has_next) {
                    result += "*";
                }
            }
        }

        return result;
    }
    // Вычисление производной монома
    Monom derivative(char var, int n = 1) const {
        if (n < 0) throw std::invalid_argument("Derivative order must be non-negative");
        if (n == 0) return *this; // Нулевая производная - сам моном

        int var_index = tolower(var) - 'a';
        if (var_index < 0 || var_index >= 26) {
            throw std::invalid_argument("Invalid variable name");
        }

        Monom result = *this;
        int power = degrees[var_index];

        if (power < n) {
            result.coefficient = 0.0;
            std::fill(result.degrees.begin(), result.degrees.end(), 0);
            return result;
        }

        for (int i = 0; i < n; ++i) {
            result.coefficient *= (power - i);
        }

        result.degrees[var_index] = power - n;

        return result;
    }
};