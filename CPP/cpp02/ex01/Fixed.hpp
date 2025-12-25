/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 15:48:38 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/08/19 15:49:47 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __FIXED_HPP__
#define __FIXED_HPP__

#include <iostream>

class Fixed
{
private:
	static const int _fractionalBits;
	int value;

public:
	Fixed();
	Fixed(const Fixed &f);
	Fixed(int value);
	Fixed(float value);
	~Fixed();
	Fixed &operator=(const Fixed &f);
	int getRawBits(void) const;
	void setRawBits(int const raw);
	float toFloat(void) const;
	int toInt(void) const;
};

std::basic_ostream<char>& operator<<(std::basic_ostream<char>& os, const Fixed &f);

#endif