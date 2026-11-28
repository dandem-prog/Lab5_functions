//Лаб.5 Вариант 7.
//Вычислить значение определенного интеграла с аналитически заданной подынтегральной
//функцией с заданной точностью eps
#include <iostream>
#include <cmath>
double Function1(double x) {
	return 1 / (1 + sqrt(2 * x));
}
double Function2(double x) {
	return exp(x) * sin(x);
}
double Function3(double x) {
	return 1 / (3 + 2 * cos(x));
}
double count_right_rectangles(double a, double b, double (*m_func)(double)) {

}
double count_left_rectangles(double a, double b, double (*m_func)(double),double eps) {
	double s1 = 0;
	double s2 = 0;
	int n = 4;
	while (abs(s1 - s2) < eps) {
		s1 = s2;

		double sum = 0;
		double h = (b - a) / n;
		for (int i = 0; i < n; ++i) {
			sum += m_func(a + i * h);
		}
		s1 = h * sum;

		n *= 2;
		sum = 0;
		h = (b - a) / n;
		for (int i = 0; i < n; ++i) {
			sum += m_func(a + i * h);
		}
		s2 = h * sum;

	}
	return s2,n;
}
double count_mid_rectangles(double a, double b, double (*m_func)(double), double eps) {
	double s1 = 0;
	double s2 = 0;
	int n = 4;
		while (abs(s1 - s2) < eps) {
			s1 = s2;

			double sum = 0;
			double h = (b - a) / n;
			for (int i = 0; i < n; ++i) {
				sum += m_func(a + i * h - h / 2);
			}
			s1 = h * sum;

			n *= 2;
			sum = 0;
			h = (b - a) / n;
			for (int i = 0; i < n; ++i) {
				sum += m_func(a + i * h - h / 2);
			}
			s2 = h * sum;

		}
	return s2,n;
}
double count_trapezoid(double a, double b, double (*m_func)(double)) {

}
double count_parabolic_trapezoid(double a, double b, double (*m_func)(double)) {

}

int main() {



}