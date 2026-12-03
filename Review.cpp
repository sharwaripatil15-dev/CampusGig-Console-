#include "Review.h"
#include "Platform.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

int Review::hiredFreelancerFor(const Platform &p, int jobId) {
  for (const auto &a : p.applications)
    if (a.getJobId() == jobId && a.getStatus() == ApplicationStatus::Accepted)
      return a.getFreelancerId();
  return -1;
}
bool Review::hasForJob(const Platform &p, int jobId) {
  for (const auto &r : p.reviews)
    if (r.jobId == jobId) return true;
  return false;
}
bool Review::submit(Platform &p, int cid, int jid, int rating, const std::string &raw) {
  const Job *job = p.findJobById(jid);
  int fId = hiredFreelancerFor(p, jid);
  if (!p.isUserInRole(cid, UserRole::Client) || !job || job->getClientId() != cid ||
      job->getStatus() != JobStatus::Completed || fId <= 0 ||
      hasForJob(p, jid) || rating < MIN_RATING || rating > MAX_RATING)
    return std::cout << "\n[ERROR] Cannot submit review for Job #" << jid << ".\n", false;
  p.reviews.emplace_back(p.nextReviewId++, jid, cid, fId, rating, raw);
  p.saveData();
  return std::cout << "\n[SUCCESS] Review submitted (" << rating << "/5).\n", true;
}
std::vector<Review> Review::getForFreelancer(const Platform &p, int fId, int page,
                                             int pageSize, int &totalPages) {
  std::vector<Review> list;
  for (auto it = p.reviews.rbegin(); it != p.reviews.rend(); ++it)
    if (it->freelancerId == fId) list.push_back(*it);
  int total = static_cast<int>(list.size());
  totalPages = (total == 0 || pageSize <= 0) ? 0 : (total + pageSize - 1) / pageSize;
  if (totalPages == 0) return {};
  page = std::max(1, std::min(page, totalPages));
  int s = (page - 1) * pageSize;
  return {list.begin() + s, list.begin() + std::min(s + pageSize, total)};
}
RatingSummary Review::getRatingSummary(const Platform &p, int fId) {
  RatingSummary s;
  int sum = 0;
  for (const auto &r : p.reviews)
    if (r.freelancerId == fId) { sum += r.rating; s.count++; }
  if (s.count > 0) s.average = static_cast<double>(sum) / s.count;
  return s;
}
void Review::reviewCompletedJobUI(Platform &p, int cid) {
  std::vector<int> ids;
  std::cout << "\n--- Completed Jobs Pending Review ---\n";
  for (const auto &j : p.jobs)
    if (j.getClientId() == cid && j.getStatus() == JobStatus::Completed &&
        !hasForJob(p, j.getId()) && hiredFreelancerFor(p, j.getId()) > 0) {
      std::cout << " - Job #" << j.getId() << " | " << j.getTitle() << "\n";
      ids.push_back(j.getId());
    }
  if (ids.empty()) { std::cout << "No completed jobs pending review.\n"; return; }
  int jid = Platform::getValidatedInt("Enter Job ID (0 to cancel): ");
  if (jid == 0 || std::find(ids.begin(), ids.end(), jid) == ids.end()) return;
  int r = Platform::getValidatedInt("Rating (1-5): ", MIN_RATING, MAX_RATING);
  std::string c;
  std::cout << "Optional Comment (Enter to skip): ";
  std::getline(std::cin, c);
  submit(p, cid, jid, r, c);
}
void Review::displayFreelancerReviewsUI(const Platform &p, int fId) {
  RatingSummary s = getRatingSummary(p, fId);
  std::cout << "\n--- My Reviews ---\n";
  if (s.count == 0) { std::cout << "No reviews yet.\n"; return; }
  std::cout << "Average: " << std::fixed << std::setprecision(2) << s.average
            << "/5.00 (" << s.count << " review(s))\n";
  int pages = 0;
  for (const auto &r : getForFreelancer(p, fId, 1, 5, pages))
    std::cout << " #" << r.id << " [" << r.rating << "/5] Job #" << r.jobId
              << (r.comment.empty() ? "" : " - \"" + r.comment + "\"") << "\n";
}
void Review::loadAll(Platform &p) {
  std::ifstream in("reviews.txt");
  for (std::string line; in.is_open() && std::getline(in, line);) {
    std::stringstream ss(line);
    std::vector<std::string> pts;
    for (std::string t; std::getline(ss, t, '|');) pts.push_back(t);
    if (pts.size() >= 5) try {
      int id = std::stoi(pts[0]);
      p.reviews.emplace_back(id, std::stoi(pts[1]), std::stoi(pts[2]),
          std::stoi(pts[3]), std::stoi(pts[4]), pts.size() > 5 ? pts[5] : "");
      if (id >= p.nextReviewId) p.nextReviewId = id + 1;
    } catch (...) {}
  }
}
void Review::saveAll(const Platform &p) {
  std::ofstream out("reviews.txt");
  for (const auto &r : p.reviews) out << r.toFileRecord() << "\n";
}
