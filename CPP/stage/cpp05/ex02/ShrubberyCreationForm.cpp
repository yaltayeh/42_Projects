/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ShrubberyCreationForm.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 12:30:00 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/18 14:35:05 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ShrubberyCreationForm.hpp"
#include <iostream>
 #include <fstream>

ShrubberyCreationForm::ShrubberyCreationForm() : AForm("ShrubberyCreationForm", 145, 137),
												 target("default")
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target) : AForm("ShrubberyCreationForm", 145, 137),
																		  target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &form) : AForm(form),
																				  target(form.target)
{
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(const ShrubberyCreationForm &form)
{
	if (this != &form)
	{
		AForm::operator=(form);
		this->target = form.target;
	}
	return (*this);
}

const std::string &ShrubberyCreationForm::getTarget() const
{
	return (target);
}

void ShrubberyCreationForm::setTarget(const std::string &target)
{
	this->target = target;
}

void ShrubberyCreationForm::execute(Bureaucrat const &executor)
{
	FORM_CHECK_NOTSIGNED(this->);
	FORM_CHECK_EXECUTE_GRADE(this->, executor.)
	
	std::ofstream ofile(std::string(target + "_shrubbery").c_str());
	ofile << "trees";
	ofile.flush();
}
