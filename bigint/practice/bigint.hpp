#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <cctype>

class bigint {
	private:
		std::string _digits;

		void _remove_leading_zeros(void);

	public:
		bigint(void);
		bigint(unsigned int value);
		bigint(const std::string& value);
		bigint(const bigint& other);
		~bigint(void);

		bigint& operator=(const bigint& other);

		const std::string& getDigits(void) const;
};

std::ostream& operator<<(std::ostream& out, const bigint& n);

#endif