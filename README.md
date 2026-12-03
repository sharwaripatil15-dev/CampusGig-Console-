# CampusGig — A College Freelancing Platform

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![Status](https://img.shields.io/badge/Status-Part%201%3A%20Console%20Complete-brightgreen.svg)]()
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Every college campus runs on micro-gigs that never make it to conventional job boards — tutoring for an upcoming midterm, logo and poster designs for a club hackathon, event photography, or quick computer hardware troubleshooting.

**CampusGig** bridges this campus gap: a verified digital marketplace connecting students, faculty, and campus-affiliated clients with talented student freelancers who can deliver.

> **Project Phase Notice**: This repository completes **Part 1: Console Version** (pure C++17 object-oriented core). The next phase is **Part 2: Website Version** (React.js frontend + C++ REST API backend).

---

## Table of Contents
- [Architecture & Design Patterns](#architecture--design-patterns)
- [Class Hierarchy](#class-hierarchy)
- [Core Features & Improvements (Part 1)](#core-features--improvements-part-1)
  - [1. College-Email Verification for Freelancers](#1-college-email-verification-for-freelancers)
  - [2. Factory Method & Smart Pointer Ownership](#2-factory-method--smart-pointer-ownership)
  - [3. Job Search / Keyword Browsing](#3-job-search--keyword-browsing)
  - [4. Input Validation, Invariants & Role Guards](#4-input-validation-invariants--role-guards)
  - [5. Permanent Job Reviews, Notifications & Audit Log](#5-permanent-job-reviews-notifications--audit-log)
  - [6. Pipe-Delimited File Persistence](#6-pipe-delimited-file-persistence)
- [File Structure](#file-structure)
- [Building and Running](#building-and-running)
- [End-to-End Walkthrough](#end-to-end-walkthrough)
- [Future Roadmap: Part 2 (Website Version)](#future-roadmap-part-2-website-version)

---

## Architecture & Design Patterns

The platform is designed around Object-Oriented Programming (OOP) principles and modern C++17 practices:
- **Abstraction**: Abstract base class `User` establishes the contract for role menus (`displayMenu()`), profile display (`displayInfo()`), and role identity (`getRoleType()`).
- **Inheritance**: `Client`, `Freelancer`, and `Admin` extend `User`, declared in their own headers (`Client.h`, `Freelancer.h`, `Admin.h`) and specializing role workflows.
- **Polymorphism**: The central engine dispatches `currentUser->displayMenu(*this)` and `getRoleType()` polymorphically at runtime based on the authenticated user's derived class.
- **Encapsulation & Invariants**: Entity fields remain private/protected; passwords are checked via `User::verifyPassword()`, `Job` exposes applicant IDs only by `const` reference paired with `addApplicant()`/`removeApplicant()`, `Review` is immutable once created, and states use strongly-typed `enum class` types (`UserRole`, `JobStatus`, `ApplicationStatus`).
- **RAII Ownership**: `Platform` manages users with `std::vector<std::unique_ptr<User>>` and deletes copy operations to preserve single ownership.
- **Factory Method Pattern**: User instantiation is unified within `Platform::createUser()`, centralizing `UserRole`-to-class mapping across both registration and flat-file loading.

---

## Class Hierarchy

```text
                      +------------------------+
                      |          User          | (Abstract Base)
                      |------------------------|
                      | - id: int              |
                      | - name: string         |
                      | - email: string        |
                      | - password: string     |
                      |------------------------|
                      | + verifyPassword()     |
                      | + getRoleType() = 0    |
                      | + displayMenu() = 0    |
                      +-----------+------------+
                                  |
        +-------------------------+-------------------------+
        |                         |                         |
+-------v-------+         +-------v-------+         +-------v-------+
|    Client     |         |  Freelancer   |         |     Admin     |
+---------------+         +---------------+         +---------------+
| + postJob()   |         | + browseJobs()|         | + viewUsers() |
| + hire()      |         | + searchJobs()|         | + viewJobs()  |
| + markDone()  |         | + applyJob()  |         | + removeUser()|
| + reviewJob() |         | + myReviews() |         +---------------+
+---------------+         +---------------+

Entities:
- Job: id, title, description, budget, status (JobStatus), clientId, applicantIds
- Application: jobId, freelancerId, proposedPrice, status (ApplicationStatus)
- Review: id, jobId, clientId, freelancerId, rating (1-5), comment (<= 300), createdAt, visible
- Platform: owns unique_ptr<User>, Job, Application, Review collections, controller loop, persistence
```

---

## Core Features & Improvements (Part 1)

### 1. College-Email Verification for Freelancers
- Trust is the foundational pillar of CampusGig. While Clients and Admins can sign up with general email addresses, **Freelancer** accounts are restricted to verified institutional emails.
- Configured via a constant near the top of `Platform.cpp`:
  ```cpp
  const std::string COLLEGE_EMAIL_DOMAIN = "@vit.edu";
  ```
- If an applicant attempts to register as a Freelancer without the designated domain, the system rejects the registration, provides feedback, and avoids consuming auto-incrementing user IDs.
- Newly registered accounts are automatically logged straight into their role dashboard via `Platform::startSession()`.

### 2. Factory Method & Smart Pointer Ownership
- User instantiation is unified in a dedicated factory method returning `std::unique_ptr<User>`:
  ```cpp
  std::unique_ptr<User> Platform::createUser(int id, UserRole role, const std::string& name,
                                             const std::string& email, const std::string& password);
  ```
- Reused cleanly in two critical places:
  1. `Platform::registerUser()` for interactive signups.
  2. `Platform::loadData()` when deserializing `users.txt`.

### 3. Job Search / Keyword Browsing
- Freelancers can browse open gigs not just sequentially, but via targeted keyword matching from the **Freelancer Menu**:
  ```text
  Option 2: Search Jobs by Keyword
  ```
- Features case-insensitive substring searching across both job **titles** and **descriptions**, displaying matching `Open` jobs in the unified `Job::display()` format.

### 4. Input Validation, Invariants & Role Guards
- **Stream State Protection**: All numeric menu choices are wrapped inside `Platform::getValidatedInt()`. Entering characters, strings, or invalid tokens recovers cleanly without infinite loops.
- **Strict Positive Quantities**: Job budgets and proposed prices reject zero and negative values via `Platform::getValidatedPositiveDouble()`, and `Job` / `Application` constructors and setters also enforce positive amounts and valid status transitions (`Open -> InProgress -> Completed`, `Pending -> Accepted/Rejected`).
- **Delimiter Safety**: `Platform::getValidatedLine()` trims whitespace, rejects blank lines, and blocks `|` in persisted inputs so flat-file records cannot be corrupted.
- **Role Verification**: `Platform::isUserInRole()` guards client, freelancer, and administrator operations.

### 5. Permanent Job Reviews, Notifications & Audit Log
- **Strict Business Rules (`Review::submit`)**:
  - Enforces in order that the actor is a `Client`, owns the job, the job is `Completed`, a `Freelancer` was hired (`Accepted`), no review already exists for that job (one review per job), the rating is a whole number from `1` to `5`, and the optional comment (`<= 300` characters) is sanitized.
  - Reviews are **permanent** once submitted.
- **Notifications & Audit Trail**:
  - Submitting a review saves the record, sends a notification to the freelancer in `notifications.txt` (displayed once upon login), and appends a timestamped `REVIEW_SUBMITTED` entry to `audit.log`.
- **Client & Freelancer Menus**:
  - **Client Menu (`7. Review a Completed Job`)**: Lists only completed jobs owned by that client that have no review yet, then prompts for a `1–5` rating and optional comment.
  - **Freelancer Menu (`6. My Reviews`)**: Displays the zero-safe rating summary (average and count, or `"No reviews yet."`) and paginated visible reviews (`5` per page), sorted newest first.

### 6. Pipe-Delimited File Persistence
Session durability is handled via pipe-delimited flat files formatted by each entity's `toFileRecord()` method:
- `users.txt`: `id|role|name|email|password`
- `jobs.txt`: `id|title|description|budget|status|clientId|applicantId1,applicantId2`
- `applications.txt`: `jobId|freelancerId|proposedPrice|status`
- `reviews.txt`: `id|jobId|clientId|freelancerId|rating|visible|createdAt|comment`
- `notifications.txt`: `userId|readFlag|timestamp|message`
- `audit.log`: `[timestamp] ACTION | details`

`Platform::loadData()` and `Review::loadAll()` validate parsed fields inside `try/catch` blocks so malformed lines are safely skipped with a warning instead of crashing startup.

---

## File Structure

```text
CampusGig-Console-/
├── User.h             # Abstract User base class & UserRole enum
├── Client.h           # Client class declaration
├── Freelancer.h       # Freelancer class declaration
├── Admin.h            # Admin class declaration
├── User.cpp           # User, Client, Freelancer, and Admin implementations
├── Job.h              # Job entity & JobStatus enum declaration
├── Job.cpp            # Job formatting, invariants, and applicant tracking
├── Application.h      # Application entity & ApplicationStatus enum declaration
├── Application.cpp    # Application formatting, invariants, and serialization
├── Review.h           # Immutable Review entity, RatingSummary & review services
├── Review.cpp         # Review validation, pagination, notifications, audit log & I/O
├── Platform.h         # Controller header, factory method signature, validation helpers
├── Platform.cpp       # Controller logic, persistence, email validation, keyword search
├── main.cpp           # Program entry point and top-level exception handling
├── Makefile           # Compilation automation for g++ (C++17)
└── README.md          # Project documentation and architectural overview
```

---

## Building and Running

### Prerequisites
- Modern C++ compiler supporting **C++17** (`g++`, `clang++`, or MSVC).
- *(Windows)* MinGW-w64 (`g++`) with static linking is supported out of the box.

### Step 1: Navigate to Project Directory

```powershell
cd path\to\CampusGig-Console-
```

### Step 2: Run the Pre-Built Executable (Windows)

If [campusgig.exe](campusgig.exe) is already compiled in the directory:

```powershell
.\campusgig.exe
```

### Step 3: Compile From Source (Windows Standalone Build)

```powershell
g++ -std=c++17 -Wall -Wextra -O2 -static -static-libgcc -static-libstdc++ -o campusgig.exe main.cpp Platform.cpp User.cpp Job.cpp Application.cpp Review.cpp
.\campusgig.exe
```

> **Why `-static -static-libgcc -static-libstdc++`?**
> On Windows, static linking embeds `libstdc++` and `libwinpthread` directly inside `campusgig.exe` so it runs without external MinGW DLLs.

### Step 4: Using `make`

```powershell
# Compile the standalone binary
make

# Run the application
make run

# Clean object files, binary, and flat-file databases/logs
make clean
```

### Step 5: Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o campusgig main.cpp Platform.cpp User.cpp Job.cpp Application.cpp Review.cpp
./campusgig
```

### Step 6: Resetting Database / Fresh Start

All user accounts, job postings, proposals, reviews, notifications, and audit logs persist in local files. To start with a fresh database:

```powershell
Remove-Item users.txt, jobs.txt, applications.txt, reviews.txt, notifications.txt, audit.log -ErrorAction SilentlyContinue
```

---

## End-to-End Walkthrough

1. **Register Admin**:
   - Register user: `Role: Admin`, `Name: Campus Admin`, `Email: admin@campusgig.internal`, `Password: admin123`.
   - Enters the Administrator Console automatically; log out to return to the main menu.
2. **Register Client**:
   - Register user: `Role: Client`, `Name: Tech Club`, `Email: techclub@gmail.com`, `Password: club123`.
   - Enters the Client Dashboard automatically.
3. **Post Job** (as Client):
   - Select `Post a New Job` $\rightarrow$ Title: `Hackathon Website Banner`, Budget: `$75.00`, then log out.
4. **Register Freelancer (Verified Student)**:
   - Attempt invalid email: `student@gmail.com` $\rightarrow$ Rejected (requires `@vit.edu`).
   - Register valid email: `alex@vit.edu` $\rightarrow$ Success! Enters the Freelancer Dashboard automatically.
5. **Search & Apply** (as Freelancer):
   - Select `Search Jobs by Keyword` $\rightarrow$ Query: `banner`.
   - Apply for Job with proposed price: `$70.00`, then log out.
6. **Hiring & Completion Workflow** (as Client):
   - Log back in as `techclub@gmail.com`.
   - `View Applicants for a Job` $\rightarrow$ `Hire a Freelancer` $\rightarrow$ Job updates to `InProgress`; hired application updates to `Accepted` (other pending applications become `Rejected`).
   - `Mark Job as Completed` once delivered $\rightarrow$ Status updates to `Completed`.
7. **Review Completed Job** (as Client) & **View Reviews** (as Freelancer):
   - Client selects `Review a Completed Job` $\rightarrow$ selects the completed job, enters rating (`1–5`) and optional comment $\rightarrow$ saves permanent review, notifies freelancer, and logs to `audit.log`.
   - Freelancer logs in $\rightarrow$ sees unread `[NOTIFICATIONS]` banner, then opens `My Reviews` to view average rating, count, and newest-first paginated reviews.

---

## Future Roadmap: Part 2 (Website Version)

Having validated all core business logic and class boundaries in the C++ console engine, the upcoming development phase transitions CampusGig into a web ecosystem:

1. **Frontend Single-Page Application (SPA)**:
   - Interactive UI built using **React.js**.
   - Responsive client dashboards, proposal editors, review views, and marketplace search filters.
2. **C++ Microservice Backend**:
   - Lightweight C++ REST API powered by **Crow** or **Pistache**.
   - Reuses the validated `User`, `Job`, `Application`, and `Review` OOP domain classes.
3. **Relational Database Storage**:
   - Schema migration from flat-file pipe-delimited text to an ACID-compliant SQL database (**SQLite** or **MySQL**).
4. **JWT Authentication & Security**:
   - Token-based session handling, hashed passwords, and college SSO / email confirmation tokens.
