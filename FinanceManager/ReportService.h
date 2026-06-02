#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <string>
#include <vector>
#include <ctime>
#include <sstream>
#include <iomanip>
#include "Expense.h"

class ReportService
{
private:
	static std::string formatDate(const tm* timeInfo);
	static void countExpensesByCategory(const std::vector<Expense>& expenses, std::string_view startDate,
		double& foodTotal, double& transportTotal, double& entertainmentTotal, double& otherTotal);

public:
	static std::string generateReportDay(const std::vector<Expense>& expenses);
	static std::string generateReportWeek(const std::vector<Expense>& expenses);
	static std::string generateReportMonth(const std::vector<Expense>& expenses);
};