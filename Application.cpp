#include "Application.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

// ============================================================================
// APPLICATION STATUS CONVERSION HELPERS
// ============================================================================
std::string applicationStatusToString(ApplicationStatus status) {
    switch (status) {
        case ApplicationStatus::Pending:  return "Pending";
        case ApplicationStatus::Accepted: return "Accepted";
        case ApplicationStatus::Rejected: return "Rejected";
    }
    throw std::invalid_argument("Unknown ApplicationStatus value.");
}

ApplicationStatus stringToApplicationStatus(const std::string& statusStr) {
    if (statusStr == "Pending")  return ApplicationStatus::Pending;
    if (statusStr == "Accepted") return ApplicationStatus::Accepted;
    if (statusStr == "Rejected") return ApplicationStatus::Rejected;
    throw std::invalid_argument("Invalid ApplicationStatus string: " + statusStr);
}

// ============================================================================
// APPLICATION IMPLEMENTATION
// ============================================================================
Application::Application(int jobId, int freelancerId, double proposedPrice, ApplicationStatus status)
    : jobId(jobId), freelancerId(freelancerId), proposedPrice(proposedPrice), status(status) {
    if (jobId <= 0 || freelancerId <= 0) {
        throw std::invalid_argument("Job ID and Freelancer ID must be positive.");
    }
    if (proposedPrice <= 0.0) {
        throw std::invalid_argument("Proposed price must be strictly positive.");
    }
}

void Application::display() const {
    std::cout << "[Application] Job ID: " << std::left << std::setw(5) << jobId
              << " | Freelancer ID: " << std::left << std::setw(5) << freelancerId
              << " | Proposed Price: $" << std::fixed << std::setprecision(2) << std::setw(8) << proposedPrice
              << " | Status: " << getStatusString() << "\n";
}

std::string Application::toFileRecord() const {
    std::ostringstream oss;
    oss << jobId << "|" << freelancerId << "|" << proposedPrice << "|" << getStatusString();
    return oss.str();
}

void Application::setProposedPrice(double newPrice) {
    if (newPrice <= 0.0) {
        throw std::invalid_argument("Proposed price must be strictly positive.");
    }
    proposedPrice = newPrice;
}

void Application::setStatus(ApplicationStatus newStatus) {
    if (status == newStatus) {
        return;
    }
    if (status != ApplicationStatus::Pending) {
        throw std::logic_error("Application status can only transition from Pending.");
    }
    status = newStatus;
}
