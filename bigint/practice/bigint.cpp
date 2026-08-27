#include "bigint.hpp"

bigint::bigint(void) : _digits("0") {}

bigint::bigint(unsigned int value) {
	std::stringstream ss;
	ss << value;
	_digits = ss.str();
}

bigint::bigint(const std::string& value) {
	if (value.empty())
		throw std::invalid_argument("invalid input");
	std::string::const_iterator it = value.begin();
	while (it != value.end()) {
		if (!std::isdigit(*it))
			throw std::invalid_argument("invalid input");
		++it;
	}
	_digits = value;
	_remove_leading_zeros();
}

void bigint::_remove_leading_zeros(void) {
	std::string::size_type pos = _digits.find_first_not_of('0');
	if (pos == std::string::npos)
		_digits = "0";
	else
		_digits.erase(0, pos);
}

bigint::bigint(const bigint& other) : _digits(other._digits) {}
bigint::~bigint(void) {}

bigint& bigint::operator=(const bigint& other) {
	if (this != &other)
		_digits = other._digits;
	return (*this);
}

const std::string& bigint::getDigits(void) const {
	return (_digits);
}

std::ostream& operator<<(std::ostream& out, const bigint& n) {
	out << n.getDigits();
	return (out);
}

bigint bigint::operator+(const bigint& other) const {
	std::string result;
	int i = _digits.size() - 1;
	int j = other._digits.size() - 1;
	int carry = 0;

	while (i >= 0 || j >= 0 || carry > 0) {
		int digit1 = (i >= 0) ? _digits[i--] - '0' : 0;
		int digit2 = (j >= 0) ? other._digits[j--] - '0' : 0;
		int sum = digit1 + digit2 + carry;
		carry = sum / 10;
		result.push_back((sum % 10) + '0');
	}
	std::reverse(result.begin(), result.end());
	return (bigint(result));
}