#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int SCHOOL_STUDENT_CAPACITY = 1000;
const char* STUDENT_FILE = "students.txt";
const char* STAFF_FILE = "staff.txt";

struct Student {
    int id;
    std::string name;
    std::string gender;
    int class_level;
    std::string section;
    std::string email;
    std::string discount;
    int marks;
};

struct Staff {
    int id;
    std::string name;
    std::string gender;
    std::string position;
};

bool read_fields(std::istringstream& row, Student& student) {
    return static_cast<bool>(row >> std::quoted(student.name)
                                 >> std::quoted(student.gender)
                                 >> student.class_level
                                 >> std::quoted(student.section)
                                 >> std::quoted(student.email)
                                 >> std::quoted(student.discount)
                                 >> student.marks);
}

bool read_fields(std::istringstream& row, Staff& staff) {
    return static_cast<bool>(row >> std::quoted(staff.name)
                                 >> std::quoted(staff.gender)
                                 >> std::quoted(staff.position));
}

void write_record(std::ostream& output, const Student& student) {
    output << student.id << ' ' << std::quoted(student.name) << ' '
           << std::quoted(student.gender) << ' ' << student.class_level << ' '
           << std::quoted(student.section) << ' ' << std::quoted(student.email) << ' '
           << std::quoted(student.discount) << ' ' << student.marks << '\n';
}

void write_record(std::ostream& output, const Staff& staff) {
    output << staff.id << ' ' << std::quoted(staff.name) << ' '
           << std::quoted(staff.gender) << ' ' << std::quoted(staff.position) << '\n';
}

template <typename Record>
bool load_records(const char* filename, std::vector<Record>& records) {
    std::ifstream input(filename);
    if (!input) return true;

    std::string line;
    int line_number = 0;
    while (std::getline(input, line)) {
        ++line_number;
        if (line.empty()) continue;
        std::istringstream row(line);
        Record record{};
        if (!(row >> record.id) || record.id < 1 || !read_fields(row, record)) {
            std::cerr << "Invalid data in " << filename << " line " << line_number << ".\n";
            return false;
        }
        records.push_back(record);
    }
    if (input.bad()) {
        std::cerr << "Could not read " << filename << ".\n";
        return false;
    }
    return true;
}

template <typename Record>
bool save_records(const char* filename, const std::vector<Record>& records) {
    std::ofstream output(filename, std::ios::trunc);
    if (!output) {
        std::cerr << "Could not save " << filename << ". Check that the folder is writable.\n";
        return false;
    }
    for (const Record& record : records) write_record(output, record);
    if (!output) {
        std::cerr << "An error occurred while writing " << filename << ".\n";
        return false;
    }
    return true;
}

int fee_for_class(int class_level) {
    if (class_level <= 2) return 5000;
    if (class_level <= 4) return 6000;
    if (class_level <= 6) return 7000;
    if (class_level <= 8) return 8500;
    return 10000;
}

int discount_percent(const std::string& discount) {
    if (discount == "Sibling") return 10;
    if (discount == "Merit") return 20;
    return 0;
}

int payable_fee(const Student& student) {
    const int fee = fee_for_class(student.class_level);
    return fee - (fee * discount_percent(student.discount) / 100);
}

std::string letter_grade(int marks) {
    if (marks >= 90) return "A+";
    if (marks >= 80) return "A";
    if (marks >= 70) return "B";
    if (marks >= 60) return "C";
    if (marks >= 50) return "D";
    return "F";
}

int next_student_id(const std::vector<Student>& students) {
    int highest = 0;
    for (const Student& student : students)
        if (student.id > highest) highest = student.id;
    return highest + 1;
}

std::string read_text(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int read_number(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return 0;
        std::istringstream input(line);
        int value;
        char extra;
        if ((input >> value) && !(input >> extra)) return value;
        std::cout << "Please enter a whole number.\n";
    }
}

bool blank(const std::string& value) {
    return value.find_first_not_of(" \t\r\n") == std::string::npos;
}

std::string read_gender() {
    while (true) {
        const std::string gender = read_text("Gender (Boys/Girls): ");
        if (gender == "B" || gender == "b" || gender == "Boy" ||
            gender == "boy" || gender == "Boys" || gender == "boys")
            return "Boys";
        if (gender == "G" || gender == "g" || gender == "Girl" ||
            gender == "girl" || gender == "Girls" || gender == "girls")
            return "Girls";
        std::cout << "Enter Boys or Girls.\n";
    }
}

std::string read_section() {
    while (true) {
        std::string section = read_text("Section (A/B): ");
        if (section == "a") section = "A";
        if (section == "b") section = "B";
        if (section == "A" || section == "B") return section;
        std::cout << "Section must be A or B.\n";
    }
}

std::string read_discount() {
    while (true) {
        std::cout << "Discount category: 0=None, 1=Sibling (10%), 2=Merit (20%)\n";
        const int choice = read_number("Choose discount: ");
        if (choice == 0) return "None";
        if (choice == 1) return "Sibling";
        if (choice == 2) return "Merit";
        std::cout << "Choose 0, 1, or 2.\n";
    }
}

int read_class_level() {
    while (true) {
        const int level = read_number("Class (1-10): ");
        if (level >= 1 && level <= 10) return level;
        std::cout << "Class must be between 1 and 10.\n";
    }
}

int find_student_index(const std::vector<Student>& students, int id) {
    for (std::size_t i = 0; i < students.size(); ++i)
        if (students[i].id == id) return static_cast<int>(i);
    return -1;
}

std::vector<Student> make_sample_students() {
    const Student first_ten[] = {
        {1, "Ayesha Khan", "Girls", 1, "A", "ayesha.khan@school.pk", "Sibling", 88},
        {2, "Muhammad Ahmed", "Boys", 2, "A", "m.ahmed@school.pk", "None", 76},
        {3, "Fatima Ali", "Girls", 3, "B", "fatima.ali@school.pk", "Merit", 94},
        {4, "Hassan Raza", "Boys", 4, "A", "hassan.raza@school.pk", "None", 69},
        {5, "Zainab Malik", "Girls", 5, "A", "zainab.malik@school.pk", "Sibling", 83},
        {6, "Usman Shah", "Boys", 6, "B", "usman.shah@school.pk", "None", 58},
        {7, "Maryam Iqbal", "Girls", 7, "B", "maryam.iqbal@school.pk", "Merit", 91},
        {8, "Bilal Hussain", "Boys", 8, "A", "bilal.hussain@school.pk", "None", 72},
        {9, "Noor Fatima", "Girls", 9, "A", "noor.fatima@school.pk", "Sibling", 86},
        {10, "Hamza Siddiqui", "Boys", 10, "B", "hamza.siddiqui@school.pk", "None", 43}
    };
    const char* boy_names[] = {
        "Muhammad Ahmed", "Hassan Raza", "Usman Shah", "Bilal Hussain", "Hamza Siddiqui",
        "Ahmad Nawaz", "Faisal Khan", "Saad Qureshi", "Haris Mahmood", "Rehan Abbas",
        "Danish Farooq", "Talha Javed", "Shoaib Akram", "Zubair Iqbal", "Noman Tariq",
        "Ammar Sheikh", "Rizwan Aslam", "Taha Younis", "Adnan Rauf", "Muneeb Khalid",
        "Ibrahim Anwar", "Shahzaib Butt", "Abdullah Mir", "Rayan Siddiqui", "Ahsan Chaudhry",
        "Owais Mehmood", "Shayan Malik", "Arham Ahmed", "Kashan Ali", "Murtaza Hussain",
        "Hammad Raza", "Areeb Shah", "Saifullah Khan", "Faizan Iqbal", "Dawood Abbas",
        "Jibran Qureshi", "Waleed Akhtar", "Furqan Javed", "Shahmeer Baig", "Aqib Nawaz",
        "Sameer Farooq", "Zain Mahmood", "Rameez Anwar", "Khizar Hayat", "Yasir Mir",
        "Atif Rauf", "Sarmad Khalil", "Rafay Tariq", "Ayan Sheikh", "Mikaal Yousaf"
    };
    const char* girl_names[] = {
        "Ayesha Khan", "Fatima Ali", "Zainab Malik", "Maryam Iqbal", "Noor Fatima",
        "Hira Ahmed", "Sana Javed", "Iqra Hussain", "Laiba Raza", "Mahnoor Shah",
        "Eman Qureshi", "Anaya Siddiqui", "Minal Tariq", "Rimsha Akhtar", "Alina Farooq",
        "Amna Khalid", "Hafsa Abbas", "Maham Younis", "Saira Nawaz", "Dua Sheikh",
        "Kinza Butt", "Areeba Chaudhry", "Mishal Anwar", "Rida Mahmood", "Sehrish Mir",
        "Aiman Rauf", "Sadia Aslam", "Nimra Bashir", "Nawal Akram", "Zoya Javed",
        "Khadija Noor", "Mehak Iqbal", "Aqsa Malik", "Anum Raza", "Hania Shah",
        "Sidra Hussain", "Rabail Khan", "Aleena Abbas", "Fiza Khalil", "Minahil Yousaf",
        "Komal Tariq", "Nashra Ali", "Sumbul Farooq", "Tania Akhtar", "Esha Nawaz",
        "Maira Sheikh", "Rameen Siddiqui", "Hoorain Ahmed", "Ayla Qureshi", "Yusra Javed"
    };

    std::vector<Student> samples(first_ten, first_ten + 10);
    int boy_index = 5;
    int girl_index = 5;
    for (int id = 11; id <= 100; ++id) {
        const bool is_boy = id % 2 == 0;
        const std::string gender = is_boy ? "Boys" : "Girls";
        const char* name = is_boy ? boy_names[boy_index++] : girl_names[girl_index++];
        const int class_level = (id - 1) % 10 + 1;
        const std::string section = ((id - 1) / 10) % 2 == 0 ? "A" : "B";
        const char* discounts[] = {"None", "Sibling", "Merit"};
        const int marks = 45 + (id * 13) % 56;
        samples.push_back(Student{
            id, name, gender, class_level, section,
            "student" + std::to_string(id) + "@school.pk",
            discounts[id % 3], marks
        });
    }
    return samples;
}

bool seed_students(std::vector<Student>& students) {
    const std::vector<Student> samples = make_sample_students();
    if (students.empty()) {
        students = samples;
        return true;
    }
    if (students.size() != 10) return false;

    for (std::size_t i = 0; i < 10; ++i) {
        if (students[i].id != samples[i].id ||
            students[i].name != samples[i].name ||
            students[i].email != samples[i].email) return false;
    }
    students.insert(students.end(), samples.begin() + 10, samples.end());
    return true;
}

void seed_staff(std::vector<Staff>& staff) {
    if (!staff.empty()) return;
    const char* male_names[] = {
        "Muhammad Iqbal", "Ali Raza", "Ahmed Khan", "Usman Malik", "Bilal Ahmed",
        "Hassan Raza", "Fahad Hussain", "Imran Shah", "Kamran Ali", "Tariq Mahmood",
        "Salman Qureshi", "Naveed Akhtar", "Asad Javed", "Omar Farooq", "Waqas Younis",
        "Zeeshan Butt", "Arslan Sheikh", "Rashid Mehmood", "Danish Iqbal", "Shoaib Anwar",
        "Adeel Chaudhry", "Faisal Abbas", "Junaid Rauf", "Kashif Nawaz", "Sajid Mir"
    };
    const char* female_names[] = {
        "Sana Khalid", "Ayesha Siddiqui", "Nadia Parveen", "Hina Javed", "Samina Akhtar",
        "Farah Iqbal", "Rabia Hussain", "Nida Shah", "Kiran Malik", "Mehwish Raza",
        "Shazia Ahmed", "Bushra Ali", "Mariam Qureshi", "Uzma Tariq", "Saima Noor",
        "Sadia Yousaf", "Ambreen Fatima", "Amina Bashir", "Noreen Abbas", "Saba Khalil",
        "Fariha Anwar", "Iram Chaudhry", "Asma Rauf", "Lubna Nawaz", "Tahira Mir"
    };

    staff.push_back(Staff{1, male_names[0], "Male", "Principal"});
    for (int i = 1; i < 25; ++i)
        staff.push_back(Staff{i + 1, male_names[i], "Male", "Management / Teacher"});
    for (int i = 0; i < 25; ++i)
        staff.push_back(Staff{i + 26, female_names[i], "Female", "Management / Teacher"});
}

void print_student(const Student& student) {
    std::cout << std::left << std::setw(5) << student.id
              << std::setw(22) << student.name
              << std::setw(8) << student.gender
              << std::setw(7) << student.class_level
              << std::setw(8) << student.section
              << std::setw(10) << student.marks
              << std::setw(7) << letter_grade(student.marks)
              << std::setw(11) << student.discount
              << "PKR " << payable_fee(student) << '\n';
}

void print_student_header() {
    std::cout << '\n' << std::left << std::setw(5) << "ID"
              << std::setw(22) << "NAME" << std::setw(8) << "GROUP"
              << std::setw(7) << "CLASS" << std::setw(8) << "SECTION"
              << std::setw(10) << "MARKS" << std::setw(7) << "GRADE"
              << std::setw(11) << "DISCOUNT" << "MONTHLY FEE\n"
              << std::string(105, '-') << '\n';
}

void list_students(const std::vector<Student>& students, const std::string& group = "") {
    int shown = 0;
    for (const Student& student : students)
        if (group.empty() || student.gender == group) ++shown;
    if (shown == 0) {
        std::cout << "No students in this group yet.\n";
        return;
    }
    print_student_header();
    for (const Student& student : students)
        if (group.empty() || student.gender == group) print_student(student);
}

void add_student(std::vector<Student>& students) {
    if (students.size() >= SCHOOL_STUDENT_CAPACITY) {
        std::cout << "The 1,000-student school capacity has been reached.\n";
        return;
    }
    Student student{};
    student.id = next_student_id(students);
    student.name = read_text("Pakistani student name: ");
    student.gender = read_gender();
    student.class_level = read_class_level();
    student.section = read_section();
    student.email = read_text("Email: ");
    student.discount = read_discount();
    student.marks = read_number("Marks (0-100): ");

    if (blank(student.name) || blank(student.email) ||
        student.marks < 0 || student.marks > 100) {
        std::cout << "Name/email are required and marks must be from 0 to 100.\n";
        return;
    }
    for (const Student& existing : students) {
        if (existing.email == student.email) {
            std::cout << "That email is already assigned to a student.\n";
            return;
        }
    }
    students.push_back(student);
    if (!save_records(STUDENT_FILE, students)) {
        students.pop_back();
        return;
    }
    std::cout << "Student added. ID " << student.id << ", grade "
              << letter_grade(student.marks) << ", monthly fee PKR "
              << payable_fee(student) << ".\n";
}

void search_student(const std::vector<Student>& students) {
    const int id = read_number("Student ID: ");
    const int index = find_student_index(students, id);
    if (index < 0) {
        std::cout << "Student not found.\n";
        return;
    }
    print_student_header();
    print_student(students[static_cast<std::size_t>(index)]);
    std::cout << "Email: " << students[static_cast<std::size_t>(index)].email << '\n';
}

void update_student(std::vector<Student>& students) {
    const int id = read_number("Student ID to update: ");
    const int index = find_student_index(students, id);
    if (index < 0) {
        std::cout << "Student not found.\n";
        return;
    }

    Student updated = students[static_cast<std::size_t>(index)];
    std::cout << "Press Enter to keep existing text fields.\n";
    std::string value = read_text("Name [" + updated.name + "]: ");
    if (!value.empty()) updated.name = value;
    value = read_text("Email [" + updated.email + "]: ");
    if (!value.empty()) updated.email = value;
    std::cout << "Current group: " << updated.gender << '\n';
    value = read_text("Change group? (y/n): ");
    if (value == "y" || value == "Y") updated.gender = read_gender();
    std::cout << "Current class/section: " << updated.class_level << "/" << updated.section << '\n';
    value = read_text("Change class and section? (y/n): ");
    if (value == "y" || value == "Y") {
        updated.class_level = read_class_level();
        updated.section = read_section();
    }
    std::cout << "Current discount: " << updated.discount << '\n';
    value = read_text("Change discount? (y/n): ");
    if (value == "y" || value == "Y") updated.discount = read_discount();
    value = read_text("New marks [" + std::to_string(updated.marks) + "]: ");
    if (!value.empty()) {
        std::istringstream mark_input(value);
        int marks;
        char extra;
        if (!(mark_input >> marks) || (mark_input >> extra) || marks < 0 || marks > 100) {
            std::cout << "Marks must be a whole number from 0 to 100. Update cancelled.\n";
            return;
        }
        updated.marks = marks;
    }

    if (blank(updated.name) || blank(updated.email)) {
        std::cout << "Name and email cannot be blank.\n";
        return;
    }
    for (const Student& existing : students) {
        if (existing.id != id && existing.email == updated.email) {
            std::cout << "That email is already assigned to another student.\n";
            return;
        }
    }
    const Student previous = students[static_cast<std::size_t>(index)];
    students[static_cast<std::size_t>(index)] = updated;
    if (!save_records(STUDENT_FILE, students)) {
        students[static_cast<std::size_t>(index)] = previous;
        return;
    }
    std::cout << "Updated. New grade: " << letter_grade(updated.marks)
              << "; monthly fee: PKR " << payable_fee(updated) << ".\n";
}

void delete_student(std::vector<Student>& students) {
    const int id = read_number("Student ID to delete: ");
    const int index = find_student_index(students, id);
    if (index < 0) {
        std::cout << "Student not found.\n";
        return;
    }
    const std::size_t position = static_cast<std::size_t>(index);
    const std::string answer = read_text("Delete " + students[position].name + "? (y/n): ");
    if (answer != "y" && answer != "Y") {
        std::cout << "Delete cancelled.\n";
        return;
    }
    const Student removed = students[position];
    students.erase(students.begin() + index);
    if (!save_records(STUDENT_FILE, students)) {
        students.insert(students.begin() + index, removed);
        return;
    }
    std::cout << "Student deleted.\n";
}

void list_staff(const std::vector<Staff>& staff) {
    std::cout << "\n" << std::left << std::setw(5) << "ID"
              << std::setw(25) << "NAME" << std::setw(12) << "GENDER"
              << "POSITION\n" << std::string(65, '-') << '\n';
    for (const Staff& member : staff) {
        std::cout << std::left << std::setw(5) << member.id
                  << std::setw(25) << member.name
                  << std::setw(12) << member.gender
                  << member.position << '\n';
    }
}

void show_school_summary(const std::vector<Student>& students,
                         const std::vector<Staff>& staff) {
    int boys = 0, girls = 0, males = 0, females = 0, principals = 0;
    for (const Student& student : students)
        if (student.gender == "Boys") ++boys;
        else ++girls;
    for (const Staff& member : staff) {
        if (member.gender == "Male") ++males;
        else ++females;
        if (member.position == "Principal") ++principals;
    }
    std::cout << "\nSCHOOL SUMMARY\n"
              << "School student capacity: " << SCHOOL_STUDENT_CAPACITY << '\n'
              << "Student records currently loaded: " << students.size()
              << " (includes 100 demo students on a fresh install)\n"
              << "Boys: " << boys << " | Girls: " << girls << '\n'
              << "Classes: 1 to 10 | Sections: A and B\n"
              << "Management staff: " << staff.size() << " ("
              << principals << " principal, " << males - principals
              << " other male staff, " << females << " female)\n";
}

void show_fee_schedule() {
    std::cout << "\nMONTHLY FEE SCHEDULE (PKR)\n";
    for (int level = 1; level <= 10; ++level)
        std::cout << "Class " << std::setw(2) << level << ": "
                  << std::setw(6) << fee_for_class(level) << '\n';
    std::cout << "\nDiscounts: None 0%, Sibling 10%, Merit 20%.\n"
              << "Discounted fee = class fee minus discount percentage.\n"
              << "Example: class 9 with a 10% sibling discount = PKR 9,000/month.\n";
}

void print_menu() {
    std::cout << "\n===============================================\n"
              << "     PAKISTANI SCHOOL MANAGEMENT SYSTEM\n"
              << "===============================================\n"
              << " 1. Add student\n"
              << " 2. List all students\n"
              << " 3. List boys\n"
              << " 4. List girls\n"
              << " 5. Search student by ID\n"
              << " 6. Update student / marks\n"
              << " 7. Delete student\n"
              << " 8. List management staff\n"
              << " 9. School summary\n"
              << "10. Show fee schedule and discounts\n"
              << " 0. Save and exit\n"
              << "-----------------------------------------------\n";
}

int main() {
    std::vector<Student> students;
    std::vector<Staff> staff;
    if (!load_records(STUDENT_FILE, students) || !load_records(STAFF_FILE, staff)) {
        std::cerr << "Fix the data file before starting the program again.\n";
        return 1;
    }

    const bool new_staff = staff.empty();
    const bool seeded_students = seed_students(students);
    seed_staff(staff);
    if (seeded_students && !save_records(STUDENT_FILE, students)) return 1;
    if (new_staff && !save_records(STAFF_FILE, staff)) return 1;

    std::cout << "Loaded " << students.size() << " student record(s) and "
              << staff.size() << " staff record(s).\n"
              << "A fresh installation includes 100 Pakistani student demo records.\n";

    while (true) {
        print_menu();
        const int choice = read_number("Choose an option: ");
        switch (choice) {
            case 1: add_student(students); break;
            case 2: list_students(students); break;
            case 3: list_students(students, "Boys"); break;
            case 4: list_students(students, "Girls"); break;
            case 5: search_student(students); break;
            case 6: update_student(students); break;
            case 7: delete_student(students); break;
            case 8: list_staff(staff); break;
            case 9: show_school_summary(students, staff); break;
            case 10: show_fee_schedule(); break;
            case 0:
                std::cout << "Goodbye.\n";
                return 0;
            default:
                std::cout << "Choose one of the options shown in the menu.\n";
        }
    }
}
