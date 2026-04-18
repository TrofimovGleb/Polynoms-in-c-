#include <iostream>
#include <vector>
#include <tuple>
#include <map>

#include "Polynom.h"

int main_creating_sum_prod() {
    Polynom p1("a^3+b^4*a^2-q");
    std::cout << "Polynom 1: " << p1.to_string() << std::endl;

    Polynom p2("x+y^2");
    std::cout << "Polynom 2: " << p2.to_string() << std::endl;

    Polynom sum = p1.add(p2);
    std::cout << "Sum: " << sum.to_string() << std::endl;

    Polynom product = p1.multiply(p2);
    std::cout << "Product: " << product.to_string() << std::endl;

    return 0;
}
int main_finding_roots() {
    Polynom p("x^3 - 6*x^2 + 11*x - 6");
    std::vector<int> roots = p.find_integer_roots();
    // roots = {1, 2, 3}
    for(auto i: roots){
        std::cout << i << ' ';
    }
    std::cout  << '\n';
    Polynom p2("x^2 + x - 6");
    roots = p2.find_integer_roots();
    // roots = {-3, 2}
    for(auto i: roots){
        std::cout << i << ' ';
    }
    std::cout  << '\n';
    try {
        Polynom p3("x*y + 1");
        roots = p3.find_integer_roots();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}
int main_dividing() {
    try {
        Polynom p1("x^3+2*x^2+x+1");
        Polynom p2("x+1");

        auto [quotient, remainder] = p1.divide(p2);

        std::cout << "Dividend: " << p1.to_string() << std::endl;
        std::cout << "Divisor: " << p2.to_string() << std::endl;
        std::cout << "Quotient: " << quotient.to_string() << std::endl;
        std::cout << "Remainder: " << remainder.to_string() << std::endl;

        // Пример с ошибкой (много переменных)
        Polynom p3("x^2+y");
        Polynom p4("x");
        auto [q, r] = p3.divide(p4); // Будет исключение
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}

int main_evaluate_equals() {
    // Пример вычисления значения
    Polynom p("2*x^2 + 3*y + 1");
    std::map<char, double> vars = {{'x', 2.0}, {'y', 3.0}};
    double value = p.evaluate(vars); // 2*4 + 3*3 + 1 = 8 + 9 + 1 = 18
    std::cout << "Value: " << value << std::endl;

    // Пример сравнения
    Polynom p1("x^2 + 2*x + 1");
    Polynom p2("(x+1)^2");
    if (p1.equals(p2)) {
        std::cout << "Polynomials are equal" << std::endl;
    }

    return 0;
}

int main_derivative() {
    // полином: 3x²y + 2xy + 5x + 7
    Polynom p("3*x^2*y + 2*x*y + 5*x + 7");
    // Первая производная по x
    Polynom dx = p.derivative('x');
    std::cout << dx.to_string() << std::endl;
    // Результат: 6xy + 2y + 5

    // Вторая производная по y
    Polynom d2y = p.derivative('y', 2);
    std::cout << d2y.to_string() << std::endl;
    // Результат: 0 (так как исходный полином линеен по y)

    return 0;
}
#include <fstream>
#include <streambuf>
using namespace std;
bool check(string &str) {
    return true;
}
vector<Polynom> a;
void save(ofstream & file, Polynom pp){
    a.push_back(pp);
    // Сохранение буфера стандартного вывода
    std::streambuf* originalCoutBuffer = std::cout.rdbuf();

    // Перенаправление стандартного вывода в файл
    std::cout.rdbuf(file.rdbuf());
    pp.simplify();
    // Вывод, который пойдёт в файл
    std::cout << a.size() << ' ' << pp.to_string() << std::endl;

    // Восстановление стандартного вывода в консоль
    std::cout.rdbuf(originalCoutBuffer);
    cout << "Polynom saved" << endl;
}
int main(){
    string s = "";

    int ads = 0;

    std::ofstream file("output.txt");
    while(s!= "exit"){
        cout << "add or operation(op)?" << endl;
        cin >> s;
        if(s == "add")
        {
            cout << "Write your Polynom -->" << endl;
            string pol;
            cin >> pol;
//            if(!check(pol)) continue;
            auto pp = Polynom(pol);
            try {
                save(file, pp);
            } catch (const std::runtime_error& e) {
                std::cout << "Wrong: " << e.what() << std::endl;
            } catch (...) {
                std::cout << "Произошло неопознанное исключение" << std::endl;
            }

        }
        if(s == "op"){
            cout << "List of operations: \n evaluate \n equal \n divide \n sum \n prod\nderiviate \nfind_roots" << endl;
            string oper;
            cin >> oper;
            if(oper == "evaluate"){
                cout << "Choose Polynom:" << endl;
                int x; cin >> x;
                cout << "Cnt of vars:" << endl;
                int nn; cin >> nn;
                std::map<char, double> variables;
                cout << "Now choose vars and vals:" << endl;
                for(int i = 0; i < nn; i++){
                    char var; int val;
                    cin >> var >> val;
                    variables[var] = val;
                }
                cout << "Result: " << a[x - 1].evaluate(variables);
            }
            else if(oper == "equal"){
                cout << "Choose nums" << endl;
                int x, y;
                cin >> x >> y;
                if (a[x - 1].equals(a[y - 1])) {
                    std::cout << "Polynomials are equal" << std::endl;
                }
                else{
                    cout << "Polynomials are not equal" << endl;
                }
            }
            else if(oper == "divide"){
                cout << "Choose nums" << endl;
                int x, y;
                cin >> x >> y;
                auto [quotient, remainder] = a[x - 1].divide(a[y - 1]);
                std::cout << "Quotient: " << quotient.to_string() << std::endl;
                std::cout << "Remainder: " << remainder.to_string() << std::endl;
            }
            else if(oper == "sum"){
                cout << "Choose nums" << endl;
                int x, y;
                cin >> x >> y;
                Polynom sum = a[x - 1].add(a[y - 1]);
                std::cout << "Sum: " << sum.to_string() << std::endl;
                cout << "Save? Y/n" << endl;
                char ans; cin >> ans;
                if(ans =='Y') {
                    save(file, sum);
                }
            }
            else if(oper == "prod"){
                cout << "Choose nums" << endl;
                int x, y;
                cin >> x >> y;
                Polynom product = a[x - 1].multiply(a[y - 1]);
                std::cout << "Product: " << product.to_string() << std::endl;
                cout << "Save? Y/n" << endl;
                char ans; cin >> ans;
                if(ans =='Y') {
                    save(file, product);
                }
            }
            else if(oper == "deriviate"){
                cout << "Choose Polynom:" << endl;
                int x; cin >> x;
                cout << "Choose Var:" << endl;
                char var; cin >> var;
                cout << "Choose Cast or Write (-1): " << endl;
                int p; cin >> p;
                if(p != -1){
                    Polynom d2y = a[x - 1].derivative(var, p);
                    std::cout << d2y.to_string() << std::endl;
                }
                else{
                    Polynom d2y = a[x - 1].derivative(var);
                    std::cout << d2y.to_string() << std::endl;
                }
            }
            else if(oper == "find_roots"){
                cout << "Choose Polynom:" << endl;
                int x; cin >> x;
                std::vector<int> roots = a[x - 1].find_integer_roots();
                // roots = {1, 2, 3}
                for(auto i: roots){
                    std::cout << i << ' ';
                }
                std::cout  << endl;
            }
            else{
                cout << "Wrong operation" << endl;
            }
        }

    }
    return 0;
}