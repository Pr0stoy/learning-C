#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cctype>
#include <clocale>
#include <cstdio>

#define BASE 22220

struct BigInt{
    int coef[2500];
    int size;
    int sign;
};

void IntCreate(char* line, BigInt& num){
    int start = 0;
    num.coef[0] = 0;
    num.size = 1;
    num.sign = 1;
    if (line[start] == '\0') {
        std::cout << "Ви неправильно ввели число";
        return;
    }
    if(line[0] == '-' && line[1] == '0'){
        std::cout << "Ви неправильно ввели число";
        return; 
    }
    if (line[0] == '-'){
        num.sign = -1;
        start = 1;
    }
    else if (line[0] == '+'){
        num.sign = 1;
        start = 1;
    }
    for (int i = start; line[i] != '\0';i++){
        if(!isdigit(line[i])){ std::cout << "Ви неправильно ввели число"; return;}
        long long carry = line[i] - '0';
        for (int j = 0; j < num.size;j++){
            long long temp = (long long)num.coef[j] * 10 + carry;
            num.coef[j] = temp % BASE;
            carry = temp / BASE;
        }
        while (carry > 0){
            num.coef[num.size] = carry % BASE;
            carry = carry / BASE;
            num.size++;
        }
    }
}
void output(BigInt& num, char* line){
    //output
    if(num.sign == -1){
        std::cout << "-" << num.coef[num.size-1];
    }
    else{
        std::cout << "+" << num.coef[num.size-1];
    }
    for (int i = num.size-2; i >= 0; i--){
        std::printf(" %05d",num.coef[i]);
    }
    //output of decimal number
    std::cout<<"\n";
    for (int i = 0; line[i] != '\0';i++){
        std::cout << line[i];
    }
}
void outputRes(BigInt& res){
    //output
    if(res.sign == -1){
        std::cout << "-" << res.coef[res.size-1];
    }
    else{
        std::cout << "+" << res.coef[res.size-1];
    }
    for (int i = res.size-2; i >= 0; i--){
            std::printf(" %05d",res.coef[i]);
        }
    std::cout<<"\n";
    //output of decimal
    BigInt temp = res;
    char digits[12000];
    int count = 0;
    if (temp.size == 1 && temp.coef[0] == 0) {
        std::cout << "0\n";
    } 
    else{
        while (!(temp.size == 1 && temp.coef[0] == 0)) {
            long long rem = 0;
            for (int i = temp.size - 1; i >= 0; i--) {
                long long cur = rem * BASE + temp.coef[i];
                temp.coef[i] = cur / 10;
                rem = cur % 10;
            }
            digits[count++] = rem + '0';
            while (temp.size > 1 && temp.coef[temp.size - 1] == 0) {
                temp.size--;
            }
        }
        if (res.sign == -1) {
            std::cout << "-";
        } else {
            std::cout << "+";
        }
        for (int i = count - 1; i >= 0; i--) {
            std::cout << digits[i];
        }
        std::cout << "\n";
    }
}
int cmp(BigInt& num1,BigInt& num2){
    if (num1.size > num2.size) return 1;
    if (num1.size < num2.size) return -1;

    for (int i = num1.size-1; i >=0;i--){
        if (num1.coef[i] > num2.coef[i]) return 1;
        if (num1.coef[i] < num2.coef[i]) return -1;
    }
    return 0;
}
void sumAbs(BigInt& num1,BigInt& num2, BigInt& res){
    if (num1.size < num2.size){
        sumAbs(num2,num1,res);
        return;
    }
    int carry = 0;
    for (int i = 0; i < num2.size; i++){
        long long temp = (long long)num1.coef[i] + num2.coef[i] + carry;
        if (temp >= BASE){
            res.coef[i] = temp - BASE;
            carry = 1;
        }
        else{
            res.coef[i] = temp;
            carry = 0;
        }
    }
    for (int i = num2.size; i < num1.size; i++){
        long long temp = (long long)num1.coef[i] + carry;
        if (temp >= BASE){
            res.coef[i] = temp - BASE;
            carry = 1;
        }
        else{
            res.coef[i] = temp;
            carry = 0;
        }
    }
    if (carry){
        res.coef[num1.size] = carry;
        res.size = num1.size+1; 
    }
    else{
        res.size = num1.size;
    }
    res.sign = num1.sign;
}
void subAbs(const BigInt& num1, const BigInt& num2, BigInt& res) {
    int carry = 0;
    for (int i = 0; i < num1.size; i++) {
        long long diff = (long long)num1.coef[i] - carry;
        if (i < num2.size) {
            diff -= num2.coef[i];
        }
        if (diff < 0) {
            diff += BASE;
            carry = 1;
        } else {
            carry = 0;
        }
        res.coef[i] = diff;
    }
    res.size = num1.size;
    while (res.size > 1 && res.coef[res.size - 1] == 0) {
        res.size--;
    }
}
void sum(BigInt& num1, BigInt& num2, BigInt& res) {
    if (num1.sign == num2.sign) {
        sumAbs(num1, num2, res);
        res.sign = num1.sign;
    } else {
        int c = cmp(num1, num2);
        if (c == 0) {
            res.coef[0] = 0;
            res.size = 1;
            res.sign = 1;
        } else if (c > 0) {
            subAbs(num1, num2, res);
            res.sign = num1.sign;
        } else {
            subAbs(num2, num1, res);
            res.sign = num2.sign;
        }
    }
}
void sub(BigInt& num1,BigInt& num2,BigInt& res){
    num2.sign = -num2.sign;
    sum(num1, num2, res);
    num2.sign = -num2.sign;
}
void mult(const BigInt& num1, const BigInt& num2, BigInt& res) {
    if ((num1.size == 1 && num1.coef[0] == 0) || (num2.size == 1 && num2.coef[0] == 0)) {
        res.coef[0] = 0;
        res.size = 1;
        res.sign = 1;
        return;
    }
    int maxSize = num1.size + num2.size;
    for (int i = 0; i < maxSize; i++) {
        res.coef[i] = 0;
    }
    for (int i = 0; i < num1.size; i++) {
        long long carry = 0;
        for (int j = 0; j < num2.size; j++) {
            long long temp = (long long)num1.coef[i] * (long long)num2.coef[j] + (long long)res.coef[i + j] + carry;
            res.coef[i + j] = temp % BASE;
            carry = temp / BASE;
        }
        res.coef[i + num2.size] += carry;
    }
    res.size = maxSize;
    while (res.size > 1 && res.coef[res.size - 1] == 0) {
        res.size--;
    }
    res.sign = (num1.sign == num2.sign) ? 1 : -1;
}
void smul(BigInt& num, int x, BigInt& res){
    if (x == 0){
        res.coef[0] = 0;
        res.sign = 1;
        res.size = 1;
        return;
    }
    long long carry = 0;
    for (int i = 0; i < num.size; i++){
        long long temp = (long long)num.coef[i] * x + carry;
        res.coef[i] = temp % BASE;
        carry = temp / BASE;
    }
    if (carry > 0){
        res.coef[num.size] = carry;
        res.size = num.size + 1;
    }
    else{
        res.size = num.size;
    }
    res.sign = 1;
}
void div(BigInt& num1, BigInt& num2, BigInt& res){
    res.coef[0] = 0;
    res.size = 1;
    res.sign = 1;
    if (num2.size == 1 && num2.coef[0] == 0) {
        std::cout << "Ділення на нуль неможливе\n";
        return;
    }
    if(cmp(num1,num2) < 0){
        return;
    }
    BigInt current;
    current.coef[0] = 0;
    current.size = 1;
    current.sign = 1;
    BigInt prod;
    for (int i = num1.size-1; i >= 0; i--){
        if(current.size == 1 && current.coef[0] == 0){
            current.coef[0] = num1.coef[i];
        }
        else{
            for (int j = current.size; j > 0; j--){
                current.coef[j] = current.coef[j-1];
            }
            current.coef[0] = num1.coef[i];
            current.size++;
        }
        int left = 0, right = BASE-1, bestX=0;
        while(left <= right){
            int mid = (left+right)/2;
            smul(num2,mid,prod);
            if (cmp(prod,current) <= 0){
                bestX = mid;
                left = mid+1;
            }
            else{
                right = mid-1;
            }
        }
        res.coef[i] = bestX;
        if(bestX>0){
            smul(num2,bestX,prod);
            subAbs(current,prod,current);
        }
    }
    res.size = num1.size;
    while(res.size > 1 && res.coef[res.size -1] == 0){
        res.size--;
    }
    res.sign = (num1.sign == num2.sign) ? 1 : -1;
}
int main(){
    setlocale(LC_CTYPE, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));
    char choice;
    char line[10000];
    BigInt num1,num2,res;
    std::cout << "Введіть перше велике число: ";
    std::cin >> line;
    IntCreate(line, num1);
    output(num1,line);
    std::cout << "\nВведіть друге велике число: ";
    std::cin >> line;
    IntCreate(line, num2);
    output(num2,line);
    while(true){
        std::cout << "\n--- Меню ---\n";
        std::cout << "+ : Додавання\n";
        std::cout << "- : Віднімання\n";
        std::cout << "* : Множення\n";
        std::cout << "/ : Ділення\n";
        std::cout << "n : Ввести нові числа\n";
        std::cout << "0 : Вихід\n";
        std::cout << "Ваш вибір: ";
        std::cin >> choice;
        if(choice == '0'){
            break;
        }
        else if(choice == 'n'){
            std::cout << "Введіть перше велике число: ";
            std::cin >> line;
            IntCreate(line, num1);
            output(num1,line);
            std::cout << "\nВведіть друге велике число: ";
            std::cin >> line;
            IntCreate(line, num2);
            output(num2,line);
        }
        else if(choice == '+'){
            sum(num1, num2, res);
            outputRes(res);
        } else if (choice == '-') {
            sub(num1, num2, res);
            outputRes(res);
        } else if (choice == '*') {
            mult(num1, num2, res);
            outputRes(res);
        } else if (choice == '/') {
            if (num2.size == 1 && num2.coef[0] == 0) {
                std::cout << "Ділення на нуль неможливе\n";
            } else {
                div(num1, num2, res);
                outputRes(res);
            }
        } else {
            std::cout << "Ви щось не так ввели\n";
        }
    }
    return 0;
}
