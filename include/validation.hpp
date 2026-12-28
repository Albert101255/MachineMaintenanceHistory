#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include "record.hpp"

#include <string>

std::string trim(const std::string& text);
bool isLeapYear(int year);
int daysInMonth(int year, int month);
int toEpochDays(int year, int month, int day);
int getTodayEpochDays();

bool parseMachineId(const std::string& raw, int& machineIndex, std::string& error);
bool parseDateWithToday(const std::string& raw, int todayDays, int& dateDays,
                        std::string& cleanedDate, std::string& error);
bool parseDate(const std::string& raw, int& dateDays,
               std::string& cleanedDate, std::string& error);
bool parseCategory(const std::string& raw, Category& out, std::string& error);

bool validateTextField(const std::string& raw, const std::string& fieldName,
                       std::string& cleaned, std::string& error);
bool validateFaultField(const std::string& raw, Category category,
                        std::string& cleaned, std::string& error);
bool validatePartsField(const std::string& raw, std::string& cleaned,
                        std::string& error);

bool parseNonNegativeDouble(const std::string& raw, const std::string& fieldName,
                            double& out, std::string& error);
bool parsePositiveInt(const std::string& raw, const std::string& fieldName,
                      int& out, std::string& error);

#endif
