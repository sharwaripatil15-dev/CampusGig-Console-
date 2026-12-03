#ifndef CAMPUSGIG_JOB_H
#define CAMPUSGIG_JOB_H

#include <string>
#include <vector>

/**
 * @enum JobStatus
 * @brief Strongly-typed lifecycle states for a posted job.
 */
enum class JobStatus {
    Open,
    InProgress,
    Completed
};

std::string jobStatusToString(JobStatus status);
JobStatus stringToJobStatus(const std::string& statusStr);

/**
 * @class Job
 * @brief Represents a freelancing project posted by a client in the campus marketplace.
 *
 * Encapsulates job details, budget, lifecycle status (Open/InProgress/Completed),
 * client ownership, and applicant tracking with invariant enforcement.
 */
class Job {
private:
    int id;
    std::string title;
    std::string description;
    double budget;
    JobStatus status;
    int clientId;
    std::vector<int> applicantIds;

public:
    Job(int id, const std::string& title, const std::string& description,
        double budget, JobStatus status, int clientId,
        const std::vector<int>& applicantIds = {});

    // Marketplace Actions
    void display() const;
    void addApplicant(int freelancerId);
    void removeApplicant(int freelancerId);
    bool hasApplicant(int freelancerId) const;
    std::string toFileRecord() const;

    // Getters (read-only encapsulation)
    int getId() const { return id; }
    const std::string& getTitle() const { return title; }
    const std::string& getDescription() const { return description; }
    double getBudget() const { return budget; }
    JobStatus getStatus() const { return status; }
    std::string getStatusString() const { return jobStatusToString(status); }
    int getClientId() const { return clientId; }
    const std::vector<int>& getApplicantIds() const { return applicantIds; }

    // Setters with invariant validation
    void setTitle(const std::string& newTitle);
    void setDescription(const std::string& newDesc);
    void setBudget(double newBudget);
    void setStatus(JobStatus newStatus);
};

#endif // CAMPUSGIG_JOB_H
