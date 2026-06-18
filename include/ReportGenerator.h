#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include "StudentManager.h"

#include <string>

class ReportGenerator {
public:
    bool generateReport(const StudentManager& manager,
                        const std::string& outputPath = "reports/student_report.txt") const;
};

#endif
