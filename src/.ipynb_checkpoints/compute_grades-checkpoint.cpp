void Student::validate() const {
    auto check_score = [](double score) {
        if (score < 0 || score > 100) {
            throw std::domain_error("Error: invalid percentage " + std::to_string(static_cast<int>(score));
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
}

void Student::compute_quiz_avg() {
    if (quiz.empty()) {
        quiz_avg = 0.0;
    } else if (quiz.size() == 1) {
        quiz_avg = quiz[0];
    } else {
        double total = std::accumlate(quiz.begin(), quiz.end(), 0.0);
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
    course_score = static_cast<int>(std::round((0.3 * hw_avg) + (0.4 * quiz_avg) + (0.3 * final_score));
}




