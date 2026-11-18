#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cctype>
#include <clocale>
struct Student{
    char name[50]; 
    char surname[50]; 
    float marks[20];
    int marks_count;
    float marks_avg;
};
int main(){
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));
    int n = 0,choice,max_students,max_marks,students_count = 0;
    float avg_marks;
    char buffer[256];
    std::cout << "Як вводити масив людей?(1-самостійно, все інше - випадково): ";
    std::cin >> choice;
    std::cin.ignore();
    std::cout << "Скільки студентів ви хочете ввести?:  ";
    std::cin >> max_students;
    std::cin.ignore();
    if (choice != 1 && max_students > 100) {
        std::cout << "Максимальна кількість унікальних комбінацій — 100. Встановлено 100.\n";
        max_students = 100;
    }
    std::cout << "Скільки тестів ви хочете провести?:  ";
    std::cin >> max_marks;
    std::cin.ignore();
    Student student[max_students];
    if (choice == 1){
        while (n < max_students){
            std::cout << "\nВведіть прізвище, і*мя та оцінку через пробіл: ";
            std::cin.getline(buffer,256);
            char* temp = strtok(buffer," ");
            if (temp == NULL || isdigit((unsigned char)temp[0])){
                std::cout << "\nВи не ввели прізвище та ім*я, перезапустіть ";
                return 0;
            }
            else{
                strcpy(student[n].surname,temp);
                
            }
            temp = strtok(NULL," ");
            if (temp == NULL || isdigit((unsigned char)temp[0])){
                std::cout << "\nВи не ввели прізвище та ім*я, перезапустіть ";
                return 0;
            }
            else{
                strcpy(student[n].name,temp);
            }
            student[n].marks_count = 0;
            avg_marks = 0;
            while(student[n].marks_count<max_marks){
                temp = strtok(NULL," ");
                if (temp == NULL) break;
                student[n].marks[student[n].marks_count] = atof(temp);
                avg_marks += student[n].marks[student[n].marks_count];
                student[n].marks_count++;
            }
            student[n].marks_avg = avg_marks/student[n].marks_count;
            n++;
        }
    }
    else{
        const char* surnames[] = {
            "Шевченко", "Коваленко", "Бондаренко", "Ткаченко", "Кравченко",
            "Олійник", "Шевчук", "Поліщук", "Бойко", "Мельник"
        };
        const char* names[] = {
            "Тарас", "Олена", "Іван", "Марія", "Олександр",
            "Анна", "Дмитро", "Софія", "Максим", "Дарина"
        };
        int num_surnames,num_names;
        for (int i = 0; i < max_students; i++){
            bool is_dupl = false;
            num_surnames = rand() % 10;
            strcpy(student[i].surname,surnames[num_surnames]);
            num_names = rand() % 10;
            strcpy(student[i].name,names[num_names]);
            for (int k = 0; k < i;k++){
                if (strcmp(student[k].surname,student[i].surname) == 0 && strcmp(student[k].name,student[i].name) == 0){
                    is_dupl = true;
                    break;
                }
            }
            if (is_dupl){
                i--;
                continue;
            }
            avg_marks = 0;
            for (int j = 0; j < max_marks;j++){
                float mark = (rand()%100) / 10.0f;
                student[i].marks[j] = mark;
                avg_marks += mark;
            }
            student[i].marks_avg = avg_marks/max_marks;
            student[i].marks_count = max_marks;
        }
    }
    for(int i = 0; i<max_students ;i++){
        if (student[i].marks_avg > 4.5) students_count++;
        // Output
        std::cout << "\n" << student[i].surname<< " " << student[i].name <<" - ";
        for(int j = 0; j<student[i].marks_count; j++){
            std::cout << " " << student[i].marks[j];
        }
        std::cout << ";  " << "Середній бал -- " << student[i].marks_avg;
    }
    float students_percent = (students_count*100.0f)/max_students;
    std::cout << "\n\nВідсоток студентів з середнім балом більше 4.5 з 10 -- " << students_percent<<"%"<<std::endl;
    for(int i = 0;i<max_students;i++){
        if (student[i].marks_avg > 4.5){
            std::cout << "\n" << student[i].surname<< " " << student[i].name << " -  " << "Середній бал -- " << student[i].marks_avg;
        }
    }
    //string work start
    char students_surnames_copy[max_students][50];
    for(int i = 0; i < max_students;i++){
        int k = 0;
        for(int j = 0; student[i].surname[j] != '\0'; j++){
            char temp = student[i].surname[j];
            if (temp == ' ' || temp == '-' || temp == '`' || temp == (char)0x92/*типографский аппостроф*/ || temp == '\'') continue;
            if (temp == 'І') temp = 'і';
            else if (temp == 'Ї') temp = 'ї';
            else if (temp == 'Є') temp = 'є';
            else if (temp == 'Ґ') temp = 'ґ';
            else temp = tolower((unsigned char)temp);
            students_surnames_copy[i][k] = temp;
            k++;
        }
        students_surnames_copy[i][k] = '\0';
    }
    char students_names_copy[max_students][50];
    for(int i = 0; i < max_students;i++){
        int k = 0;
        for(int j = 0; student[i].name[j] != '\0'; j++){
            char temp = student[i].name[j];
            if (temp == ' ' || temp == '-' || temp == '`' || temp == (char)0x92/*типографский аппостроф*/ || temp == '\'') continue;
            if (temp == 'І') temp = 'і';
            else if (temp == 'Ї') temp = 'ї';
            else if (temp == 'Є') temp = 'є';
            else if (temp == 'Ґ') temp = 'ґ';
            else temp = tolower((unsigned char)temp);
            students_names_copy[i][k] = temp;
            k++;
        }
        students_names_copy[i][k] = '\0';
    }
    //string work end
    //string analysis start
    const char* glas = "аеєиіїоуюя";
    const char* prig = "бвгґджзйклмнпрстфхцчшщ";
    std::cout << "\n\n--- Аналіз рядків ---";
    for (int i = 0; i < max_students; i++){
        std::cout << "\n  Студент: " << student[i].surname << " " << student[i].name << std::endl;
        for (int j = 0; students_names_copy[i][j] != '\0';j++){
            int count = 0, first_index = -1,last_index = -1;
            for (int a = 0; students_surnames_copy[i][a] != '\0';a++){
                if (students_surnames_copy[i][a] == students_names_copy[i][j]){
                    count++;
                    if (first_index == -1) first_index = a;
                    last_index = a;
                }
            }
            if (count > 0) {
                std::cout << "  Буква '" << students_names_copy[i][j] << "': зустрічається " << count << " раз(ів), перший індекс = " << first_index << ", останній індекс = " << last_index << "\n";
            } else {
                std::cout << "  Буква '" << students_names_copy[i][j] << "': у прізвищі відсутня\n";
            }
        }
        int g_count = 0,p_count = 0, surname_len = strlen(students_surnames_copy[i]);
        //glasnie
        for (int j = 0; j < surname_len;j++){
            if(strchr(glas,students_surnames_copy[i][j]) != NULL) g_count++;
        }
        float glas_toAll = (float)g_count/surname_len;
        std::cout << "  Частка голосних у прізвищі: " << g_count << "/" << surname_len << " (" << glas_toAll << ")\n";
        //soglasnie
        for(int j = 0; students_names_copy[i][j] != '\0';j++){
            if(strchr(prig,students_names_copy[i][j]) != NULL) p_count++;
        }
        std::cout << "  Кількість приголосних в імені: " << p_count << std::endl;
    }
}