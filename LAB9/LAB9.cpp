#include <iostream>
#include <deque>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <iterator>
#include <vector>
#include <iomanip>
const int STUDENTS_COUNT = 20; 

/**
 * @brief Класс, представляющий студента.
 * 
 * Содержит информацию о студенте: его имя и средний балл. 
 */
class Student{
    public:
    std::string name;
    double average_grade;
    Student(const std::string student_name, double student_grade): 
    name(student_name), average_grade(student_grade){}
};

/**
 * @brief Компаратор студентов.
 * 
 * Возвращает лямбда-функцию, которая сравнивает двух студентов по их 
 * среднему баллу (average_grade). Направление сортировки задается параметром.
 * 
 * @param ascending Если true — сортировка по возрастанию балла, если false — по убыванию.
 * @return Лямбда-функция, принимающая двух студентов и возвращающая bool.
 */
auto createGradeComparator(bool ascending){
    auto comp = [ascending](const Student& student_1, const Student& student_2){
        if(ascending){
            return student_1.average_grade < student_2.average_grade; 
        }else{
            return student_1.average_grade > student_2.average_grade; 
        }
    };
    return comp;
}

int main(){
    srand(time(0));
    std::deque<Student> students;
    double grade_bonus = 1.25;
    
    for(int i = 0; i < STUDENTS_COUNT; i++){
        std::string prefix = (i % 2 == 0) ? "Anna_" : "Student_"; 
        std::string generated_name = prefix + std::to_string(i);
        double random_grade = 2.0 + (rand() % 31) / 10.0;
        students.push_front(Student(generated_name, random_grade));
    }
    std::cout << "Students list before sort: " << std::endl;
    for (const auto& s : students) { 
        std::cout << std::left << std::setw(15) << s.name << " | Grade: " << s.average_grade << "\n";
    }
    std::sort(students.begin(), students.end(), createGradeComparator(false));

    auto search_condition = [](const Student& target_student){
        return target_student.name[0] == 'A' && target_student.average_grade > 4.0;
    };
    std::cout << "\nSearch result\n";
    auto it = std::find_if(students.begin(), students.end(), search_condition);
    if (it != students.end()){
        std::cout << "Found: " << it->name << std::endl;
    } else {
        std::cout << "Student with name starting with 'A' and grade > 4.0 not found" << std::endl;
    }

    auto bonus = [grade_bonus](Student& gb_student){
        gb_student.average_grade += grade_bonus;
    };
    std::cout << "\nStudents list before bonus: " << std::endl;
    for (const auto& s : students) { 
        std::cout << std::left << std::setw(15) << s.name << " | Grade: " << s.average_grade << "\n";
    }

    std::for_each(students.begin(), students.end(), bonus);
    
    std::cout << "\nStudents list after bonus: " << std::endl;
    for (const auto& s : students) { 
        std::cout << std::left << std::setw(15) << s.name << " | Grade: " << s.average_grade << "\n";
    }

    std::vector<Student> good_grades_students;
    auto condition_grade = [](const Student& good_student){
        return good_student.average_grade > 4.5;
    };
    std::copy_if(students.begin(), students.end(), std::back_inserter(good_grades_students), condition_grade);
    
    std::cout << "\n--- Excellent students (grade > 4.5) ---\n";
    for(const auto& students_list : good_grades_students){
        std::cout << std::left << std::setw(15) << students_list.name << " | Grade: " << students_list.average_grade << "\n";
    }
    std::cout << "====================================\n";

    std::sort(good_grades_students.begin(), good_grades_students.end(), createGradeComparator(false));

    std::cout << "\n Excellent students after sorting\n";
    for(const auto& s : good_grades_students){
        std::cout << s.name << ": " << s.average_grade << std::endl;
    }
}