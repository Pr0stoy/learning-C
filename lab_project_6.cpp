#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cctype>
#include <clocale>
#include <cstdio>

#define MAX_STUDENTS 100
#define MAX_NAME 50
#define MAX_MARKS 20
#define TXT_FILE "students.txt"
#define BIN_FILE "students.bin"
#define MAX(a,b) (((a>b))?(a):(b))

#define VERBOSE
#ifdef VERBOSE
    #define LOG(...) std::printf(__VA_ARGS__)
#else
    #define LOG(...)
#endif
struct Student{
    char name[MAX_NAME]; 
    char surname[MAX_NAME]; 
    float marks[MAX_MARKS];
    int marks_count;
    float marks_avg;
};
void fillMan(Student student[], int max_students, int max_marks){
    int n = 0;
    float avg_marks;
    char buffer[256];
    while (n < max_students){
        std::cout << "\nВведіть прізвище, і*мя та оцінку через пробіл: ";
        std::cin.getline(buffer,256);
        char* temp = strtok(buffer," ");
        if (temp == NULL || isdigit((unsigned char)temp[0])){
            std::cout << "\nВи не ввели прізвище та ім*я, перезапустіть ";
            continue;
        }
        else{
            strcpy(student[n].surname,temp);
            
        }
        temp = strtok(NULL," ");
        if (temp == NULL || isdigit((unsigned char)temp[0])){
            std::cout << "\nВи не ввели прізвище та ім*я, перезапустіть ";
            continue;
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
        student[n].marks_avg = (student[n].marks_count > 0) ? (avg_marks/student[n].marks_count): 0;
        n++;
    }
}
void fillAuto(Student student[], int max_students, int max_marks){
    float avg_marks;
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
void analysis(Student student[],int max_students){
    if (max_students <= 0) {
    std::cout << "Список порожній! Спочатку введіть або завантажте студентів.\n";
    return;
    }
    int students_count = 0;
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
    char students_surnames_copy[MAX_STUDENTS][MAX_NAME];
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
    char students_names_copy[MAX_STUDENTS][MAX_NAME];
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
void saveBin(Student student[], int max_students){
    if (max_students <= 0) return;
    else{
        FILE* file = std::fopen(BIN_FILE,"wb");
        if (!file){
            std::cout << "Error occured while opening file \n";
            return;
        }
        int written = std::fwrite(student, sizeof(Student), max_students, file);
        LOG("У бінарний файл %s успішно записано %d студентів (%zu байт).\n", BIN_FILE, written, written * sizeof(Student));
        std::fclose(file);
    }
    //show list
    FILE* read_file = std::fopen(BIN_FILE,"rb");
    if (!read_file){
        std::cout << "Error occured while opening file for reading \n";
        return;
    }
    std::cout << "\n--- Вміст масиву, зчитаного з бінарного файлу " << BIN_FILE << " ---\n";
    Student temp;
    while (std::fread(&temp, sizeof(Student), 1, read_file) == 1){
        std::cout<< "\n" << temp.surname << " " << temp.name << " -";
        for (int j = 0; j < temp.marks_count; j++){
            std::cout << " " << temp.marks[j];
        }
    }
    std::fclose(read_file);
}

void loadBin(Student student[],int& max_students){
    FILE* file = std::fopen(BIN_FILE,"rb");
    if(!file){
        std::cout << "Error occured while opening file \n";
        return;
    }
    int read = std::fread(student, sizeof(Student), MAX_STUDENTS, file);
    max_students = read;
    LOG("З бінарного файлу %s успішно зчитано %d студентів (%zu байт).\n", BIN_FILE, read, read * sizeof(Student));
    std::fclose(file);
    //show list
    FILE* read_file = std::fopen(BIN_FILE,"rb");
    if (!read_file){
        std::cout << "Error occured while opening file for reading \n";
        return;
    }
    std::cout << "\n--- Вміст масиву, зчитаного з бінарного файлу " << BIN_FILE << " ---\n";
    Student temp;
    while (std::fread(&temp, sizeof(Student), 1, read_file) == 1){
        std::cout<< "\n" << temp.surname << " " << temp.name << " -";
        for (int j = 0; j < temp.marks_count; j++){
            std::cout << " " << temp.marks[j];
        }
    }
    std::fclose(read_file);
}
void changeBin(){
    char old_surname[MAX_NAME], new_surname[MAX_NAME];
    std::cout << "Яке прізвище ви хочете змінити та на яке?(Введіть через пробіл):  ";
    std::cin >> old_surname >> new_surname;
    FILE* file = std::fopen(BIN_FILE,"r+b");
    if(!file){
        std::cout << "Error occured while opening file \n";
        return;
    }
    Student temp;
    bool found = false;
    while(std::fread(&temp, sizeof(Student),1,file)==1){
        if (std::strcmp(temp.surname,old_surname) == 0){
            std::strcpy(temp.surname,new_surname);
            std::fseek(file, -(long)sizeof(Student),SEEK_CUR);
            std::fwrite(&temp,sizeof(Student),1,file);
            LOG("В бінарному файлі %s успішно змінено прізвище %s на %s.\n", BIN_FILE, old_surname, new_surname);
            found = true;
            break;
        }
    }
    if (!found){
            std::cout << "Студента з прізвищем " << old_surname << " не знайдено";
    }
    std::fclose(file);
}
void saveText(Student student[], int max_students){
    if (max_students <= 0) return;
    else{
        FILE* file = std::fopen(TXT_FILE,"w");
        if (!file){
            std::cout << "Error occured while opening file \n";
            return;
        }
        for (int i = 0; i < max_students;i++){
            std::fprintf(file, "%s %s %d", student[i].surname, student[i].name, student[i].marks_count);
            for (int j = 0; j < student[i].marks_count; j++){
                std::fprintf(file," %.2f",student[i].marks[j]);
            }
            std::fprintf(file,"\n");
        }
        LOG("У текстовий файл %s успішно записано %d студентів.\n", TXT_FILE, max_students);
        std::fclose(file);
    }
    //show list
    FILE* read_file = std::fopen(TXT_FILE,"r");
    if (!read_file){
        std::cout << "Error occured while opening file for reading \n";
        return;
    }
    std::cout << "\n--- Вміст масиву, зчитаний із текстового файлу " << TXT_FILE << " ---\n";
    char buffer[256];
    while (std::fgets(buffer, sizeof(buffer), read_file) != NULL){
        std::cout << buffer;
    }
    std::fclose(read_file);
}
void loadText(Student student[], int& max_students){
    FILE* file = std::fopen(TXT_FILE,"r");
    if (!file){
        std::cout << "Error occured while opening file \n";
        return;
    }
    max_students = 0;
    char buffer[256];
    while (max_students < MAX_STUDENTS && std::fgets(buffer,sizeof(buffer),file) != 0){
        char* temp = strtok(buffer," \n\r");
        if (temp == NULL || isdigit((unsigned char)temp[0])) continue;
        strcpy(student[max_students].surname,temp);
        temp = strtok(NULL," \n\r");
        if (temp == NULL || isdigit((unsigned char)temp[0])) continue;
        strcpy(student[max_students].name,temp);
        temp = strtok(NULL," \n\r");
        if (temp == NULL) continue;
        student[max_students].marks_count = atoi(temp);
        float avg_marks = 0;
        int n = 0;
        while(n<student[max_students].marks_count){
            temp = strtok(NULL," \n\r");
            if (temp == NULL) break;
            student[max_students].marks[n] = atof(temp);
            avg_marks += student[max_students].marks[n];
            n++;
        }
        student[max_students].marks_avg = (student[max_students].marks_count > 0) ? (avg_marks/student[max_students].marks_count): 0;
        max_students++;
    }
    LOG("З текстового файлу %s успішно зчитано %d студентів.\n", TXT_FILE, max_students);
    std::fclose(file);
    //show list
    FILE* read_file = std::fopen(TXT_FILE,"r");
    if (!read_file){
        std::cout << "Error occured while opening file for reading \n";
        return;
    }
    std::cout << "\n--- Вміст масиву, зчитаний із текстового файлу " << TXT_FILE << " ---\n";
    char line[256];
    while (std::fgets(line, sizeof(line), read_file) != NULL){
        std::cout << line;
    }
    std::fclose(read_file);
}
void longest_name(){
    FILE* file = std::fopen(TXT_FILE,"r");
    if (!file){
        std::cout << "Error occured while opening file \n";
        return;
    }
    int max_len = 0;
    char long_name[MAX_NAME] = "";
    char buffer[256];
    while (std::fgets(buffer,sizeof(buffer),file)!=NULL){
        strtok(buffer," \n\r");
        char* name = strtok(NULL," \n\r");
        int len = (name != NULL) ? std::strlen(name) : 0;
        if (MAX(max_len,len)!=max_len){
            max_len = len;
            std::strcpy(long_name,name);
        }
    }
    std::cout << "Найдовше ім*я - " << long_name << " (" << max_len << " букв)\n";
    LOG("Пошук у файлі %s завершено. Найдовше ім'я: %s (%d символів).\n", TXT_FILE, long_name, max_len);
    std::fclose(file);
}
int main(){
    setlocale(LC_CTYPE, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));
    int choice,max_students = 0,max_marks = 0;
    Student student[MAX_STUDENTS];
    while (true){
    std::cout << "\n1 - Ввести самостійно\n"
                << "2 - Випадково\n"
                << "3 - Аналіз (5 лаба)\n"
                << "4 - Зберегти в бінарний\n"
                << "5 - Завантажити з бінарного\n"
                << "6 - Замінити прізвище в бінарному\n"
                << "7 - Зберегти в текстовий\n"
                << "8 - Завантажити з текстового\n"
                << "9 - Найдовше ім'я в текстовому\n"
                << "0 - Вихід\n"
                << "Вибір: ";
    std::cin >> choice;
    if (choice == 0) break;
    else if (choice == 1 || choice ==2){
        std::cout << "Скільки студентів ви хочете ввести?(Максимум 100):  ";
        std::cin >> max_students;
        std::cout << "Скільки тестів ви хочете провести?(Максмум 20):  ";
        std::cin >> max_marks;
        std::cin.ignore();
        if(choice == 1) /**/ fillMan(student,max_students,max_marks);
        else /**/ fillAuto(student,max_students,max_marks);  
    }
    else if(choice == 3) /**/ analysis(student,max_students);
    else if(choice == 4) /**/ saveBin(student,max_students);
    else if(choice == 5) /**/ loadBin(student,max_students);
    else if(choice == 6) /**/ changeBin();
    else if(choice == 7) /**/ saveText(student,max_students);
    else if(choice == 8) /**/ loadText(student,max_students);
    else if(choice == 9) /**/ longest_name();
    }
}
