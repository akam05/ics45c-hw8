#include "compute_grades.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <algorithm>
#include <cctype>
#include <iterator>
#include <istream>
#include <ostream>
#include <compare>
#include <iosfwd>
#include <string>
#include <vector>
#include <numeric>
#include <numeric>  
#include <iomanip>    
#include <sstream>   
#include <stdexcept>  
#include <tuple>

void Student::validate() const {
    auto check_score = [](double score) {
        if (score < 0 || score > 100) {
            throw std::domain_error("Error: invalid percentage " + std::to_string(static_cast<int>(score)));
        }
    };

    std::for_each(quiz.begin(), quiz.end(), check_score);
    std::for_each(hw.begin(), hw.end(), check_score);
    check_score(final_score);
}

void Student::compute_grade() {
    validate();
    compute_hw_avg();
    compute_quiz_avg();
    compute_course_score();

    if (course_score >= 97) {
        course_grade = "A+";
    } else if (course_score >= 93) {
        course_grade = "A";
    } else if (course_score >= 90) {
        course_grade = "A-";
    } else if (course_score >= 87) {
        course_grade = "B+";
    } else if (course_score >= 83) {
        course_grade = "B";
    } else if (course_score >= 80) {
        course_grade = "B-";
    } else if (course_score >= 77) {
        course_grade = "C+";
    } else if (course_score >= 73) {
        course_grade = "C";
    }  else if (course_score >= 70) {
        course_grade = "C-";
    } else if (course_score >= 67) {
        course_grade = "D+";
    } else if (course_score >= 63) {
        course_grade = "D";
    }else if (course_score >= 60) {
        course_grade = "D-";
    } else { 
        course_grade = "F";
    }
}

void Student::compute_quiz_avg() {
    if (quiz.empty()) {
        quiz_avg = 0.0;
    } else if (quiz.size() == 1) {
        quiz_avg = quiz[0];
    } else {
        double total = std::accumulate(quiz.begin(), quiz.end(), 0.0);
        int low = *std::min_element(quiz.begin(), quiz.end());
        quiz_avg = (total - low) / (quiz.size() - 1);
    }
}

void Student::compute_hw_avg() {
    if (hw.empty()) {
        hw_avg = 0.0;
    } else {
        hw_avg = std::accumulate(hw.begin(), hw.end(), 0.0) / hw.size();  
    }
}

void Student::compute_course_score()  {
    course_score = static_cast<int>(std::round((0.3 * hw_avg) + (0.4 * quiz_avg) + (0.3 * final_score)));
}

std::strong_ordering Student::operator<=>(const Student&  other) const {
    return std::tie(last_name, first_name) <=>  std::tie(other.last_name, other.first_name);
}

bool Student::operator==(const Student& other) const {
    return std::tie(last_name, first_name) == std::tie(other.last_name, other.first_name);
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
    out << std::left
        << std::setw(8) << "Name:" << s.first_name << ' '
        << s.last_name << '\n'
        << std::setw(8) << "HW Ave:" << s.hw_avg << '\n'
        << std::setw(8) << "QZ Ave:" << s.quiz_avg << '\n'
        << std::setw(8) << "Final:" << s.final_score << '\n'
        << std::setw(8) << "Total:" << s.course_score << '\n'
        << std::setw(8) << "Grade:" << s.course_grade << "\n";
    return out;
}

std::istream& operator>>(std::istream& in, Student& s) {
    s = Student{}; // Reset to default values.

    std::string line;
    bool started = false;

    while (std::getline(in, line)) {
        std::istringstream row{line};
        std::string keyword;
        row >> keyword;

        if (keyword.empty()) {
            if (started) {
                return in; 
            }
            continue; 
        }

        started = true;

        if (keyword == "Name") {
            row >> s.first_name >> s.last_name;

            std::string extra;
            while (row >> extra) {
                s.last_name += " " + extra;
            }
        } else if (keyword == "Quiz") {
            int score;
            while (row >> score) {
                s.quiz.push_back(score);
            }
        } else if (keyword == "HW") {
            int score;
            while (row >> score) {
                s.hw.push_back(score);
            }
        } else if (keyword == "Final") {
            row >> s.final_score;
        }
    }
    return in;
}

void Gradebook::compute_grades() {
    std::for_each(students.begin(), students.end(), [](Student& s) {
        s.compute_grade();
    });
}

void Gradebook::sort() {
    std::sort(students.begin(), students.end());
}

void Gradebook::validate() const {
    std::for_each(students.begin(), students.end(), [](const Student& s) {
        s.validate();
    });
}

std::istream& operator>>(std::istream& in, Gradebook& b) {
    b.students.clear();
    Student s{};
    while (in >> s) {
        b.students.push_back(s);
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
    std::copy(
        b.students.begin(), b.students.end(),
        std::ostream_iterator<Student>{out, '\n'}
    );
    return out;
}
