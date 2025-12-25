/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RobotomyRequestForm.cpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 12:30:03 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/04 09:02:07 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RobotomyRequestForm.hpp"
#include <iostream>
#include <cstdlib>

RobotomyRequestForm::RobotomyRequestForm() : AForm("RobotomyRequestForm", 72, 45),
											 target("default")
{
}

RobotomyRequestForm::RobotomyRequestForm(const std::string &target) : AForm("RobotomyRequestForm", 72, 45),
																	  target(target)
{
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm &form) : AForm(form),
																			target(form.target)
{
}

RobotomyRequestForm::~RobotomyRequestForm()
{
}

RobotomyRequestForm &RobotomyRequestForm::operator=(const RobotomyRequestForm &form)
{
	if (this != &form)
	{
		AForm::operator=(form);
		this->target = form.target;
	}
	return (*this);
}

const std::string &RobotomyRequestForm::getTarget() const
{
	return (target);
}

void RobotomyRequestForm::setTarget(const std::string &target)
{
	this->target = target;
}

void RobotomyRequestForm::execute(Bureaucrat const &executor)
{
	static const std::string sounds[] = {
		"BZZZZZT-KRZZZZ-WHRRRR-CLANK!",
		"ZRRRRT-BEEP-BOOP-SYSTEM OVERRIDE!",
		"VVVVVVVVRRR-KCHK-BZZZT!",
		"WHRRRRR-ZAP!-BZZZZZZZT-[silence]",
		"BZZZT-CLUNK-reboot tone 🎶 ROBOT MODE: ACTIVATED.",
		"KRRRRRZZZKKK-GZZZZT-(metal grinding)-SCREEEEEE!",
		"BRRRRRT-CRRRRK-BZZZZZZZ-[distorted static]",
		"ZAP!-SPARK!-BRRRRR-*Windows startup noise plays* 🤖",
	};

	FORM_CHECK_NOTSIGNED(this->);
	FORM_CHECK_EXECUTE_GRADE(this->, executor.)
	
	int numSounds = sizeof(sounds) / sizeof(sounds[0]);
	for (size_t i = 0; i < 2; i++)
	{
		int index = rand() % numSounds;
		std::cout << target << ": " << sounds[index] << std::endl;
	}
	if (rand() % 100 < 50)
		std::cout << target << ": BZZZT-DING! beep boop, I am robot now." << std::endl;
	else 
		std::cout << target << ": WHRRR-BZZZT-💀 does not compute..." << std::endl;
}
