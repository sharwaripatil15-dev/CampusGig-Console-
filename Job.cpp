#include "Job.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <stdexcept>

// ============================================================================
// JOB STATUS CONVERSION HELPERS
// ============================================================================
std::string jobStatusToString(JobStatus status) {
    switch (status) {
        case JobStatus::Open:       return "Open";
        case JobStatus::InProgress: return "InProgress";
        case JobStatus::Completed:  return "Completed";
    }
    throw std::invalid_argument("Unknown JobStatus value.");
}

JobStatus stringToJobStatus(const std::string& statusStr) {
    if (statusStr == "Open")       return JobStatus::Open;
    if (statusStr == "InProgress") return JobStatus::InProgress;
    if (statusStr == "Completed")  return JobStatus::Completed;
    throw std::invalid_argument("Invalid JobStatus string: " + statusStr);
}

// ============================================================================
// JOB IMPLEMENTATION
// ============================================================================
Job::Job(int id, const std::string& title, const std::string& description,
         double budget, JobStatus status, int clientId,
         const std::vector<int>& applicantIds)
    : id(id), title(title), description(description),
      budget(budget), status(status), clientId(clientId), applicantIds(applicantIds) {
    if (id <= 0 || clientId <= 0) {
        throw std::invalid_argument("Job ID and Client ID must be positive.");
    }
    if (title.empty() || description.empty()) {
        throw std::invalid_argument("Job title and description cannot be empty.");
    }
    if (budget <= 0.0) {
        throw std::invalid_argument("Job budget must be strictly positive.");
    }
}

void Job::display() const {
    std::cout << "\n+-------------------------------------------------------------+\n";
    std::cout << "| Job ID      : " << std::left << std::setw(44) << id << "|\n";
    std::cout << "| Title       : " << std::left << std::setw(44) << title << "|\n";
    std::cout << "| Status      : " << std::left << std::setw(44) << getStatusString() << "|\n";
    std::cout << "| Budget      : $" << std::fixed << std::setprecision(2)
              << std::left << std::setw(43) << budget << "|\n";
    std::cout << "| Client ID   : " << std::left << std::setw(44) << clientId << "|\n";
    std::cout << "| Applicants  : " << std::left << std::setw(44) << applicantIds.size() << "|\n";
    std::cout << "| Description : " << std::left << std::setw(44)
              << (description.length() > 44 ? description.substr(0, 41) + "..." : description) << "|\n";
    std::cout << "+-------------------------------------------------------------+\n";
}

void Job::addApplicant(int freelancerId) {
    if (freelancerId <= 0) {
        throw std::invalid_argument("Freelancer ID must be positive.");
    }
    if (!hasApplicant(freelancerId)) {
        applicantIds.push_back(freelancerId);
    }
}

void Job::removeApplicant(int freelancerId) {
    applicantIds.erase(
        std::remove(applicantIds.begin(), applicantIds.end(), freelancerId),
        applicantIds.end()
    );
}

bool Job::hasApplicant(int freelancerId) const {
    return std::find(applicantIds.begin(), applicantIds.end(), freelancerId) != applicantIds.end();
}

std::string Job::toFileRecord() const {
    std::ostringstream oss;
    oss << id << "|" << title << "|" << description << "|"
        << budget << "|" << getStatusString() << "|" << clientId << "|";
    for (size_t i = 0; i < applicantIds.size(); ++i) {
        oss << applicantIds[i];
        if (i + 1 < applicantIds.size()) {
            oss << ",";
        }
    }
    return oss.str();
}

void Job::setTitle(const std::string& newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Job title cannot be empty.");
    }
    title = newTitle;
}

void Job::setDescription(const std::string& newDesc) {
    if (newDesc.empty()) {
        throw std::invalid_argument("Job description cannot be empty.");
    }
    description = newDesc;
}

void Job::setBudget(double newBudget) {
    if (newBudget <= 0.0) {
        throw std::invalid_argument("Job budget must be strictly positive.");
    }
    budget = newBudget;
}

void Job::setStatus(JobStatus newStatus) {
    if (status == newStatus) {
        return;
    }
    bool validTransition =
        (status == JobStatus::Open && newStatus == JobStatus::InProgress) ||
        (status == JobStatus::InProgress && newStatus == JobStatus::Completed);
    if (!validTransition) {
        throw std::logic_error("Invalid JobStatus transition from " +
                               getStatusString() + " to " + jobStatusToString(newStatus) + ".");
    }
    status = newStatus;
}
