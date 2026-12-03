#ifndef CAMPUSGIG_REVIEW_H
#define CAMPUSGIG_REVIEW_H

#include <stdexcept>
#include <string>
#include <vector>

class Platform;

struct RatingSummary {
    int count = 0;
    double average = 0.0;
};

class Review {
private:
    int id, jobId, clientId, freelancerId, rating;
    std::string comment;
    static int hiredFreelancerFor(const Platform& p, int jobId);

public:
    static constexpr int MIN_RATING = 1, MAX_RATING = 5;
    static constexpr size_t MAX_COMMENT_LENGTH = 300;

    Review(int id, int jobId, int clientId, int freelancerId, int rating,
           const std::string& raw)
        : id(id), jobId(jobId), clientId(clientId),
          freelancerId(freelancerId), rating(rating) {
        if (id <= 0 || jobId <= 0 || clientId <= 0 || freelancerId <= 0 ||
            rating < MIN_RATING || rating > MAX_RATING)
            throw std::invalid_argument("Invalid Review data.");
        for (char c : raw)
            comment.push_back(c == '|' ? '/' : (c == '\n' || c == '\r' ? ' ' : c));
        if (comment.size() > MAX_COMMENT_LENGTH)
            comment.resize(MAX_COMMENT_LENGTH);
    }
    std::string toFileRecord() const {
        return std::to_string(id) + "|" + std::to_string(jobId) + "|" + std::to_string(clientId) + "|" +
               std::to_string(freelancerId) + "|" + std::to_string(rating) + "|" + comment;
    }

    int getId() const { return id; }
    int getJobId() const { return jobId; }
    int getClientId() const { return clientId; }
    int getFreelancerId() const { return freelancerId; }
    int getRating() const { return rating; }
    const std::string& getComment() const { return comment; }

    static bool hasForJob(const Platform& p, int jobId);
    static bool submit(Platform& p, int clientId, int jobId, int rating, const std::string& rawComment);
    static std::vector<Review> getForFreelancer(const Platform& p, int freelancerId, int page, int pageSize, int& totalPages);
    static RatingSummary getRatingSummary(const Platform& p, int freelancerId);
    static void reviewCompletedJobUI(Platform& p, int clientId);
    static void displayFreelancerReviewsUI(const Platform& p, int freelancerId);
    static void loadAll(Platform& p);
    static void saveAll(const Platform& p);
};

#endif // CAMPUSGIG_REVIEW_H
