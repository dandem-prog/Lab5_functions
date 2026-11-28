//Лаб.5 Вариант 7.
//Вычислить значение определенного интеграла с аналитически заданной подынтегральной
//функцией с заданной точностью eps
#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
#include <tuple>
#include <iomanip>
double Function1(double x) {
	return 1 / (1 + sqrt(2 * x));
}
double Function2(double x) {
	return exp(x) * sin(x);
}
double Function3(double x) {
	return 1 / (3 + 2 * cos(x));
}
double count_sum_right_rectangles(double a, double b, int n, double (*m_func)(double)) {
	double sum = 0;
	double h = (b - a) / n;
	for (int i = 0; i < n; ++i) {
		sum += m_func(a + (static_cast<double>(i) + 1) * h);
	}
	return sum * h;
}
std::tuple<double, int> count_right_rectangles(double a, double b, double (*m_func)(double), double eps) {
	int n = 4;
	double s1 = count_sum_right_rectangles(a, b, n, m_func);
	double s2 = 0;
	while (abs(s1 - s2) >= eps) {
		s1 = s2;

		s1 = count_sum_right_rectangles(a, b, n, m_func);
		n *= 2;
		s2 = count_sum_right_rectangles(a, b, n, m_func);

	}
	return { s2,n };
}
double count_sum_left_rectangles(double a, double b, int n, double (*m_func)(double)) {
	double sum = 0;
	double h = (b - a) / n;
	for (int i = 0; i < n; ++i) {
		sum += m_func(a + i * h);
	}
	return sum * h;
}
std::tuple<double, int> count_left_rectangles(double a, double b, double (*m_func)(double),double eps) {
	int n = 4;
	double s1 = count_sum_left_rectangles(a, b, n, m_func);
	double s2 = 0;
	while (abs(s1 - s2) >= eps) {
		s1 = s2;

		s1 = count_sum_left_rectangles(a, b, n, m_func);
		n *= 2;
		s2 = count_sum_left_rectangles(a, b, n, m_func);

	}
	return { s2,n };
}
double count_sum_mid_rectangles(double a, double b, int n, double (*m_func)(double)) {
	double sum = 0;
	double h = (b - a) / n;
	for (int i = 0; i < n; ++i) {
		sum += m_func(a + i * h + h / 2);
	}
	return sum * h;
}
std::tuple<double,int> count_mid_rectangles(double a, double b, double (*m_func)(double), double eps) {
	int n = 4;
	double s1 = count_sum_mid_rectangles(a, b, n, m_func);
	double s2 = 0;
		while (abs(s1 - s2) >= eps) {
			s1 = s2;

			s1 = count_sum_mid_rectangles(a,b,n,m_func);
			n *= 2;
			s2 = count_sum_mid_rectangles(a, b, n, m_func);

		}
		return { s2,n };
}
double count_sum_trapezoid(double a, double b, int n, double (*m_func)(double)) {
	double sum = (m_func(a) + m_func(b)) / 2.0;
	double h = (b - a) / n;
	for (int i = 1; i < n; ++i) {
		sum += m_func(a + i * h);
	}
	return sum * h;
}
std::tuple<double, int> count_trapezoid(double a, double b, double (*m_func)(double), double eps) {
	int n = 4;
	double s1 = count_sum_trapezoid(a, b, n, m_func);
	double s2 = 0;
	while (abs(s1 - s2) >= eps) {
		s1 = s2;

		s1 = count_sum_trapezoid(a, b, n, m_func);
		n *= 2;
		s2 = count_sum_trapezoid(a, b, n, m_func);

	}
	return { s2,n };
}
double count_sum_parabolic_trapezoid(double a, double b, int n, double (*m_func)(double)) {
	double sum = m_func(a) + m_func(b);
	double h = (b - a) / n;
	for (int i = 1; i < n; i++) {
		double x = a + i * h;
		if (i % 2 != 0) {
			sum += 4.0 * m_func(x); 
		}
		else {
			sum += 2.0 * m_func(x); 
		}
	}
	return sum * (h / 3.0);
}
std::tuple<double, int> count_parabolic_trapezoid(double a, double b, double (*m_func)(double),double eps) {
	int n = 4;
	double s1 = count_sum_parabolic_trapezoid(a, b, n, m_func);
	double s2 = 0;
	while (abs(s1 - s2) >= eps) {
		s1 = s2;

		s1 = count_sum_parabolic_trapezoid(a, b, n, m_func);
		n *= 2;
		s2 = count_sum_parabolic_trapezoid(a, b, n, m_func);

	}
	return { s2,n };
}

int main() {
	double pi = M_PI;
	std::cout << "enter precision eps \n";
	double eps;
	std::cin >> eps;

	std::cout << std::fixed << std::setprecision(10);

	auto [o1, o2] = count_left_rectangles(0, 1, Function1, eps);
	std::cout << "first function value(left rectangles) is " << o1 << " n for precision is " << o2 << '\n';
	auto [o3, o4] = count_parabolic_trapezoid(0, 1, Function1, eps);
	std::cout << "first function value(parabolic trapezoid) is " << o3 << " n for precision is " << o4 << '\n';

	auto [o5, o6] = count_right_rectangles(0, pi / 4, Function2, eps);
	std::cout << "second function value(right rectangles) is " << o5 << " n for precision is " << o6 << '\n';
	auto [o7, o8] = count_trapezoid(0, pi / 4, Function2, eps);
	std::cout << "second function value(trapezoid) is " << o7 << " n for precision is " << o8 << '\n';

	auto [o9, o10] = count_mid_rectangles(0, pi / 6, Function3, eps);
	std::cout << "third function value(mid rectangles) is " << o9 << " n for precision is " << o10 << '\n';
	auto [o11, o12] = count_parabolic_trapezoid(0, pi / 6, Function3, eps);
	std::cout << "third function value(parabolic trapezoid) is " << o11 << " n for precision is " << o12 << '\n';

	return 0;
}