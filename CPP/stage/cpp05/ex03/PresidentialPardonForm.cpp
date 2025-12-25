/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PresidentialPardonForm.cpp                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 12:30:00 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/10/21 12:36:27 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PresidentialPardonForm.hpp"
#include <iostream>

PresidentialPardonForm::PresidentialPardonForm() : AForm("PresidentialPardonForm", 25, 5),
												   target("default")
{
}

PresidentialPardonForm::PresidentialPardonForm(const std::string &target) : AForm("PresidentialPardonForm", 25, 5),
																			target(target)
{
}

PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm &form) : AForm(form),
																					 target(form.target)
{
}

PresidentialPardonForm::~PresidentialPardonForm()
{
}

PresidentialPardonForm &PresidentialPardonForm::operator=(const PresidentialPardonForm &form)
{
	if (this != &form)
	{
		AForm::operator=(form);
		this->target = form.target;
	}
	return (*this);
}

const std::string &PresidentialPardonForm::getTarget() const
{
    return (target);
}

void PresidentialPardonForm::setTarget(const std::string &target)
{
	this->target = target;
}

void PresidentialPardonForm::execute(Bureaucrat const &executor)
{
	FORM_CHECK_NOTSIGNED(this->);
	FORM_CHECK_EXECUTE_GRADE(this->, executor.)

	std::cout << executor.getName() << ": " << target << " has been pardoned by Zaphod Beeblebrox." << std::endl;
}

