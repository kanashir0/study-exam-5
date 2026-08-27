#include "vect2.hpp"

vect2::vect2(void) : _x(0), _y(0) {}

vect2::vect2(int x, int y) : _x(x), _y(y) {}

vect2::vect2(const vect2 &other) : _x(other._x), _y(other._y) {}

vect2::~vect2(void) {}

vect2& vect2::operator=(const vect2 &other) {
	_x = other._x;
	_y = other._y;
	return (*this);
}

int& vect2::operator[](int index) {
	return (index == 0 ? _x : _y);
}

const int& vect2::operator[](int index) const {
	return (index == 0 ? _x : _y);
}

std::ostream& operator<<(std::ostream& str, const vect2& v) {
	str << "{" << v[0] << ", " << v[1] << "}";
	return (str); 
}

vect2 vect2::operator+(const vect2& other) const {
	return (vect2(_x + other._x, _y + other._y));
}

vect2 vect2::operator-(const vect2& other) const {
	return (vect2(_x - other._x, _y - other._y));
}

vect2 vect2::operator*(int scalar) const {
	return (vect2(_x * scalar, _y * scalar));
}

vect2 operator*(int scalar, const vect2& v) {
	return (v * scalar);
}

vect2& vect2::operator+=(const vect2& other) {
	*this = *this + other;
	return (*this);
}

vect2& vect2::operator-=(const vect2& other) {
	*this = *this - other;
	return (*this);
}

vect2& vect2::operator*=(int scalar) {
	*this = *this * scalar;
	return (*this);
}

vect2& vect2::operator++(void) {
	_x++;
	_y++;
	return (*this);
}

vect2 vect2::operator++(int) {
	vect2 tmp(*this);
	++(*this);
	return (tmp);
}

vect2& vect2::operator--(void) {
	_x--;
	_y--;
	return (*this);
}

vect2 vect2::operator--(int) {
	vect2 tmp(*this);
	--(*this);
	return (tmp);
}

vect2 vect2::operator-(void) const {
	return (vect2(-_x, -_y));
}

bool vect2::operator==(const vect2& other) const {
	return ((_x == other._x) && (_y == other._y));
}

bool vect2::operator!=(const vect2& other) const {
	return (!(*this == other));
}