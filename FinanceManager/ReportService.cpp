#include "ReportService.h"

std::string ReportService::formatDate(const tm* timeInfo)
{
	std::ostringstream out;
	out << (timeInfo->tm_year + 1900) << "-"
		<< std::setw(2) << std::setfill('0') << (timeInfo->tm_mon + 1) << "-"
		<< std::setw(2) << std::setfill('0') << timeInfo->tm_mday;
	return out.str();
}

void ReportService::countExpensesByCategory(const std::vector<Expense>& expenses, std::string_view startDate,
	double& foodTotal, double& transportTotal, double& entertainmentTotal, double& otherTotal)
{
	for (const auto& expense : expenses)
	{
		if (expense.getDate() < startDate)
			continue;

		if (expense.getCategory() == "Їжа")
			foodTotal += expense.getAmount();
		else if (expense.getCategory() == "Транспорт")
			transportTotal += expense.getAmount();
		else if (expense.getCategory() == "Розваги")
			entertainmentTotal += expense.getAmount();
		else if (expense.getCategory() == "Інше")
			otherTotal += expense.getAmount();
	}
}

std::string ReportService::generateReportDay(const std::vector<Expense>& expenses)
{
	time_t t = time(nullptr);
	tm* now = localtime(&t);
	std::string date = formatDate(now);

	double foodTotal = 0,
		transportTotal = 0,
		entertainmentTotal = 0,
		otherTotal = 0;

	countExpensesByCategory(expenses, date, foodTotal, transportTotal, entertainmentTotal, otherTotal);

	std::string report = std::string("===== Звіт за день =====\n") +
		"Дата: " + date + "\n\n" +
		"Їжа : " + std::to_string(foodTotal) + " UAH\n" +
		"Транспорт : " + std::to_string(transportTotal) + " UAH\n" +
		"Розваги : " + std::to_string(entertainmentTotal) + " UAH\n" +
		"Інше : " + std::to_string(otherTotal) + " UAH\n\n" +
		"--------------------------------\n" +
		"ЗАГАЛЬНО : " + std::to_string(foodTotal + transportTotal + entertainmentTotal + otherTotal) + " UAH\n";

	return report;
}

std::string ReportService::generateReportWeek(const std::vector<Expense>& expenses)
{
	time_t t = time(nullptr);
	tm* now = localtime(&t);
	std::string date = formatDate(now);

	now->tm_mday -= 7;
	time_t t2 = mktime(now);
	tm weekAgoInfo = *localtime(&t2);
	std::string weekAgoDate = formatDate(&weekAgoInfo);

	double foodTotal = 0,
		transportTotal = 0,
		entertainmentTotal = 0,
		otherTotal = 0;

	countExpensesByCategory(expenses, weekAgoDate, foodTotal, transportTotal, entertainmentTotal, otherTotal);

	std::string report = std::string("===== Звіт за тиждень =====\n") +
		"Дата: " + date + " - " + weekAgoDate + "\n\n" +
		"Їжа : " + std::to_string(foodTotal) + " UAH\n" +
		"Транспорт : " + std::to_string(transportTotal) + " UAH\n" +
		"Розваги : " + std::to_string(entertainmentTotal) + " UAH\n" +
		"Інше : " + std::to_string(otherTotal) + " UAH\n\n" +
		"--------------------------------\n" +
		"ЗАГАЛЬНО : " + std::to_string(foodTotal + transportTotal + entertainmentTotal + otherTotal) + " UAH\n";

	return report;
}

std::string ReportService::generateReportMonth(const std::vector<Expense>& expenses)
{
	time_t t = time(nullptr);
	tm* now = localtime(&t);
	std::string date = formatDate(now);

	now->tm_mon -= 1;
	time_t t2 = mktime(now);
	tm monthAgoInfo = *localtime(&t2);
	std::string monthAgoDate = formatDate(&monthAgoInfo);

	double foodTotal = 0,
		transportTotal = 0,
		entertainmentTotal = 0,
		otherTotal = 0;

	countExpensesByCategory(expenses, monthAgoDate, foodTotal, transportTotal, entertainmentTotal, otherTotal);

	std::string report = std::string("===== Звіт за місяць =====\n") +
		"Дата: " + date + " - " + monthAgoDate + "\n\n" +
		"Їжа : " + std::to_string(foodTotal) + " UAH\n" +
		"Транспорт : " + std::to_string(transportTotal) + " UAH\n" +
		"Розваги : " + std::to_string(entertainmentTotal) + " UAH\n" +
		"Інше : " + std::to_string(otherTotal) + " UAH\n\n" +
		"--------------------------------\n" +
		"ЗАГАЛЬНО : " + std::to_string(foodTotal + transportTotal + entertainmentTotal + otherTotal) + " UAH\n";

	return report;
}