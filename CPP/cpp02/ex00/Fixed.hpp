/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 15:48:31 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/08/19 15:49:41 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __FIXED_HPP__
#define __FIXED_HPP__

class Fixed
{
private:
	static int const _fractionalBits;
	int value;

public:
	Fixed();
	Fixed(Fixed &f);
	~Fixed();
	Fixed &operator=(const Fixed &f);
	int getRawBits(void) const;
	void setRawBits(int const raw);
};

#endif