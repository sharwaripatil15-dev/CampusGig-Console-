#ifndef CAMPUSGIG_APPLICATION_H
#define CAMPUSGIG_APPLICATION_H

#include <string>

/**
 * @enum ApplicationStatus
 * @brief Strongly-typed review states for a freelancer's proposal.
 */
enum class ApplicationStatus {
    Pending,
    Accepted,
    Rejected
};

std::string applicationStatusToString(ApplicationStatus status);
ApplicationStatus stringToApplicationStatus(const std::string& statusStr);

/**
 * @class Application
 * @brief Represents a proposal submitted by a student freelancer for a posted job.
 *
 * Encapsulates the job ID reference, freelancer ID reference, proposed price,
 * and review status (Pending, Accepted, Rejected) with invariant enforcement.
 */
class Application {
private:
    int jobId;
    int freelancerId;
    double proposedPrice;
    ApplicationStatus status;

public:
    Application(int jobId, int freelancerId, double proposedPrice,
                ApplicationStatus status = ApplicationStatus::Pending);

    // Display & Persistence
    void display() const;
    std::string toFileRecord() const;

    // Getters
    int getJobId() const { return jobId; }
    int getFreelancerId() const { return freelancerId; }
    double getProposedPrice() const { return proposedPrice; }
    ApplicationStatus getStatus() const { return status; }
    std::string getStatusString() const { return applicationStatusToString(status); }

    // Setters with invariant validation
    void setProposedPrice(double newPrice);
    void setStatus(ApplicationStatus newStatus);
};

#endif // CAMPUSGIG_APPLICATION_H
