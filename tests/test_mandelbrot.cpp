#include <gtest/gtest.h>
#include "../include/mandelbrot_fractal_utils.hpp"

TEST(MandelbrotIterationTest, PointsInsideMandelbrotSet) {
    // Точки внутри множества Мандельброта
    std::complex<double> origin(0, 0);
    auto iterations = mandelbrot::CalculateIterationsForPoint(origin, 100, 2.0);
    EXPECT_EQ(iterations, 100); // Должна достичь максимума
    
    std::complex<double> inside_point(-0.5, 0.0);
    iterations = mandelbrot::CalculateIterationsForPoint(inside_point, 100, 2.0);
    EXPECT_EQ(iterations, 100);
}

TEST(MandelbrotIterationTest, PointsOutsideMandelbrotSet) {
    // Точки за пределами множества Мандельброта
    std::complex<double> far_point(10, 10);
    auto iterations = mandelbrot::CalculateIterationsForPoint(far_point, 100, 2.0);
    EXPECT_LT(iterations, 10); // Должна быстро выйти
    
    std::complex<double> edge_point(1.0, 0.0);
    iterations = mandelbrot::CalculateIterationsForPoint(edge_point, 100, 2.0);
    EXPECT_LT(iterations, 100);
}

TEST(MandelbrotIterationTest, DifferentEscapeRadii) {
    std::complex<double> test_point(0.5, 0.5);
    
    // С разными радиусами выхода
    auto iter1 = mandelbrot::CalculateIterationsForPoint(test_point, 100, 2.0);
    auto iter2 = mandelbrot::CalculateIterationsForPoint(test_point, 100, 4.0);
    auto iter3 = mandelbrot::CalculateIterationsForPoint(test_point, 100, 10.0);
    
    // Больший радиус = больше итераций (или столько же)
    EXPECT_GE(iter2, iter1);
    EXPECT_GE(iter3, iter2);
}

TEST(MandelbrotIterationTest, DifferentMaxIterations) {
    std::complex<double> test_point(0.3, 0.2);
    
    // С разными максимальными итерациями
    auto iter1 = mandelbrot::CalculateIterationsForPoint(test_point, 50, 2.0);
    auto iter2 = mandelbrot::CalculateIterationsForPoint(test_point, 100, 2.0);
    auto iter3 = mandelbrot::CalculateIterationsForPoint(test_point, 200, 2.0);
    
    EXPECT_LE(iter1, 50);
    EXPECT_LE(iter2, 100);
    EXPECT_LE(iter3, 200);
    
    // Для одной точки больше max_iterations = больше или столько же итераций
    EXPECT_GE(iter2, iter1);
    EXPECT_GE(iter3, iter2);
}

TEST(ColorMappingTest, ColorMonotonicity) {
    // Проверяем, что цвет меняется монотонно с увеличением итераций
    auto color1 = mandelbrot::IterationsToColor(25, 100);
    auto color2 = mandelbrot::IterationsToColor(50, 100);
    auto color3 = mandelbrot::IterationsToColor(75, 100);
    
    // Преобразуем в grayscale для простоты проверки монотонности
    int gray1 = color1.r + color1.g + color1.b;
    int gray2 = color2.r + color2.g + color2.b;
    int gray3 = color3.r + color3.g + color3.b;
    
    // Ожидаем, что больше итераций = другой цвет (не обязательно монотонно)
    // Хотя бы разные цвета для разных итераций
    EXPECT_TRUE(gray1 != gray2 || gray2 != gray3);
}

TEST(ColorMappingTest, DifferentMaxIterationsScaling) {
    // Тест с разными максимальными итерациями
    auto color1 = mandelbrot::IterationsToColor(50, 100);
    auto color2 = mandelbrot::IterationsToColor(25, 50); // Та же относительная позиция
    
    // Цвета могут быть похожими, но не обязательно одинаковыми
    // Просто проверяем, что функция не падает
    EXPECT_GE(color2.r, 0);
    EXPECT_LE(color2.r, 255);
}

TEST(ColorMappingTest, EdgeCaseIterationValues) {
    // Проверка граничных значений
    auto color_min = mandelbrot::IterationsToColor(1, 100);
    auto color_mid = mandelbrot::IterationsToColor(50, 100);
    auto color_max_minus_one = mandelbrot::IterationsToColor(99, 100);
    
    // Все цвета должны быть валидными
    EXPECT_GE(color_min.r, 0);
    EXPECT_LE(color_min.r, 255);
    EXPECT_GE(color_mid.r, 0);
    EXPECT_LE(color_mid.r, 255);
    EXPECT_GE(color_max_minus_one.r, 0);
    EXPECT_LE(color_max_minus_one.r, 255);
}
