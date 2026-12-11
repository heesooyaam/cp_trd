/**
 * Author: cp_trd
 * License: CC0
 * Description: Базовый 3D-вектор: +, -, умножение на число, dot --
 *  скалярное, cross -- векторное произведение, norm -- длина.
 *  (b-a).cross(c-a) -- нормаль к плоскости abc; её длина / 2 --
 *  площадь треугольника. Смешанное произведение u.dot(v.cross(w))
 *  равно ориентированному объёму параллелепипеда.
 *  Для ll следить за переполнением произведений. unit() только для
 *  вещественного T и ненулевого вектора; нормаль ненулевая, если
 *  точки не коллинеарны. Для сравнения double нужен допуск задачи.
 * Usage: Vec3<double> a(1,0,0), b(0,1,0); auto z = a.cross(b);
 */
#pragma once
template <class T> struct Vec3 {
    T x = 0, y = 0, z = 0;
    Vec3() = default;
    Vec3(T x, T y, T z) : x(x), y(y), z(z) {}
    Vec3 operator+(Vec3 b) const {
        return {x + b.x, y + b.y, z + b.z};
    }
    Vec3 operator-(Vec3 b) const {
        return {x - b.x, y - b.y, z - b.z};
    }
    Vec3 operator*(T k) const { return {x * k, y * k, z * k}; }
    T dot(Vec3 b) const { return x * b.x + y * b.y + z * b.z; }
    Vec3 cross(Vec3 b) const {
        return {y * b.z - z * b.y, z * b.x - x * b.z,
                x * b.y - y * b.x};
    }
    T norm2() const { return dot(*this); }
    double norm() const { return sqrt(double(norm2())); }
    Vec3 unit() const {
        static_assert(is_floating_point_v<T>);
        assert(norm() > 0);
        return *this * (T(1) / norm());
    }
};
