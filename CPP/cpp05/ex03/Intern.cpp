#include "Intern.hpp"
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 19:51:55 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/01 20:00:25 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Intern.hpp"
#include "sstream"


AForm *init_shrubbery_creation_form(const std::string &target) {
	return (AForm *)(new ShrubberyCreationForm(target));
}

AForm *init_robotomy_request_form(const std::string &target) {
	return (AForm *)(new RobotomyRequestForm(target));
}

AForm *init_presidential_pardon_form(const std::string &target) {
	return (AForm *)(new PresidentialPardonForm(target));
}

const struct FormEntry forms[] = {
	DEFINE_FORM("shrubbery creation", init_shrubbery_creation_form),
	DEFINE_FORM("robotomy request", init_robotomy_request_form),
	DEFINE_FORM("presidential pardon", init_presidential_pardon_form),
};

Intern::Intern()
{
}

Intern::Intern(const Intern &intern)
{
	(void)intern;
}

Intern &Intern::operator=(const Intern &other)
{
	(void)other;
	return (*this);
}

Intern::~Intern()
{
}

AForm *Intern::makeForm(const std::string &form_request, const std::string &target)
{
	// const size_t formsCount = sizeof(forms) / sizeof(forms[0]);
	// for (size_t i = 0; i < formsCount; i++)
	// {
	// 	if (forms[i].name == form_request)
	// 		return (forms[i].creator(target));
	// }
	(void)target;
	throw(Intern::InterNotFoundFormException(form_request, __FILE__, __LINE__));
}

Intern::InterNotFoundFormException::InterNotFoundFormException(const std::string form_name)
{
	std::ostringstream oss;

	oss << "Intern could not create form: '" << form_name << "' - form type not found";
	InterNotFoundFormException::message = oss.str();
}

Intern::InterNotFoundFormException::InterNotFoundFormException(const std::string form_name, const char *file, int line)
{
	std::ostringstream oss;

	oss << "Intern could not create form: '" << form_name << "' - form type not found (at " << file << ":" << line << ")";
	InterNotFoundFormException::message = oss.str();
}

Intern::InterNotFoundFormException::~InterNotFoundFormException() throw()
{
}

const char *Intern::InterNotFoundFormException::what() const throw()
{
	return (message.c_str());
}
