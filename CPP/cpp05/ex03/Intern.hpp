/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 19:51:53 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/18 14:41:54 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

struct FormEntry
{
	const std::string &name;
	AForm *(*creator)(const std::string &target);
};

#define DEFINE_FORM(name, init_func) \
	{name, init_func}

class Intern
{
public:
	Intern();
	Intern(const Intern &intern);
	Intern &operator=(const Intern &other);
	~Intern();

	AForm *makeForm(const std::string &form_request, const std::string &target);

	class InterNotFoundFormException : public std::exception
	{
	private:
		std::string message;

	public:
		InterNotFoundFormException(const std::string form_name);
		InterNotFoundFormException(const std::string form_name, const char *file, int line);
		~InterNotFoundFormException() throw();
		const char *what() const throw();
	};
};
