/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_main01.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 09:15:00 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/04 09:15:00 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>

void testHeader(const std::string& test)
{
	std::cout << "\n========== " << test << " ==========" << std::endl;
}

int main()
{
	std::cout << "=== EX01: FORM & BUREAUCRAT TESTING ===" << std::endl;

	testHeader("Testing Valid Form Creation");
	try
	{
		Form form1("Tax Form", 50, 25);
		Form form2("License Application", 100, 75);
		Form form3("Top Secret", 1, 1);
		
		std::cout << form1 << std::endl;
		std::cout << form2 << std::endl;
		std::cout << form3 << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Invalid Form Creation - Invalid Grades");
	try
	{
		Form invalid1("Invalid", 0, 50); // Sign grade too high
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception (sign grade 0): " << e.what() << std::endl;
	}

	try
	{
		Form invalid2("Invalid", 50, 151); // Execute grade too low
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception (execute grade 151): " << e.what() << std::endl;
	}

	testHeader("Testing Form Signing - Success Cases");
	try
	{
		Bureaucrat alice("Alice", 1);  // High rank
		Bureaucrat bob("Bob", 50);     // Medium rank
		Form form1("Form1", 60, 30);   // Bob can sign, Alice can execute
		Form form2("Form2", 40, 20);   // Only Alice can sign and execute
		
		std::cout << "Before signing:" << std::endl;
		std::cout << form1 << std::endl;
		std::cout << form2 << std::endl;
		
		bob.signForm(form1);  // Should succeed
		alice.signForm(form2); // Should succeed
		
		std::cout << "\nAfter signing:" << std::endl;
		std::cout << form1 << std::endl;
		std::cout << form2 << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Form Signing - Failure Cases");
	try
	{
		Bureaucrat charlie("Charlie", 100); // Low rank
		Form secretForm("Top Secret", 10, 5); // Requires high rank
		
		std::cout << "Before signing attempt:" << std::endl;
		std::cout << secretForm << std::endl;
		
		charlie.signForm(secretForm); // Should fail
		
		std::cout << "After signing attempt:" << std::endl;
		std::cout << secretForm << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Double Signing");
	try
	{
		Bureaucrat alice("Alice", 1);
		Form form("Test Form", 50, 25);
		
		alice.signForm(form); // First signing - should succeed
		alice.signForm(form); // Second signing - should not change anything
		
		std::cout << form << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Form Copy Constructor and Assignment");
	try
	{
		Form original("Original", 50, 25);
		Bureaucrat signer("Signer", 1);
		signer.signForm(original);
		
		std::cout << "Original form: " << original << std::endl;
		
		Form copy(original);
		std::cout << "Copy form: " << copy << std::endl;
		
		Form assigned("Assigned", 100, 75);
		assigned = original;
		std::cout << "Assigned form: " << assigned << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Form Getters");
	try
	{
		Form form("Test", 42, 24);
		Bureaucrat signer("Signer", 1);
		
		std::cout << "Name: " << form.getName() << std::endl;
		std::cout << "Sign Grade: " << form.getGradeToSign() << std::endl;
		std::cout << "Execute Grade: " << form.getGradeToExecute() << std::endl;
		std::cout << "Is Signed: " << (form.getIsSigned() ? "Yes" : "No") << std::endl;
		
		signer.signForm(form);
		std::cout << "Is Signed (after signing): " << (form.getIsSigned() ? "Yes" : "No") << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Edge Cases");
	try
	{
		// Test with exact grade requirements
		Bureaucrat exact("Exact", 50);
		Form exactForm("Exact Form", 50, 50);
		
		exact.signForm(exactForm);
		std::cout << "Exact grade signing: " << exactForm << std::endl;
		
		// Test with grade one off
		Bureaucrat tooLow("TooLow", 51);
		Form strictForm("Strict Form", 50, 50);
		
		tooLow.signForm(strictForm); // Should fail
		std::cout << "Too low grade signing: " << strictForm << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== EX01 TESTING COMPLETE ===" << std::endl;
	return 0;
}
