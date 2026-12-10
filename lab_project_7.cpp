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
        std::cout << "¬и неправильно ввели число";
        return;
    }
    if(line[0] == '-' && line[1] == '0'){
        std::cout << "¬и неправильно ввели число";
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
        if(!isdigit(line[i])){ std::cout << "¬и неправильно ввели число"; return;}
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
    if(num.sign == -1){
        std::cout << "-" << num.coef[num.size-1];
    }
    else{
        std::cout << "+" << num.coef[num.size-1];
    }
    for (int i = num.size-2; i >= 0; i--){
            std::printf(" %05d",num.coef[i]);
        }
    std::cout<<"\n";
    for (int i = 0; line[i] != '\0';i++){
        std::cout << line[i];
    }
}
void sum(BigInt& num1,BigInt& num2, BigInt& res){
    if (num1.size < num2.size){
        sum(num2,num1,res);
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
}
int main(){
    setlocale(LC_CTYPE, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));
    char choice;
    char line[10000];
    BigInt num1,num2,res;
    std::cout << "¬вед≥ть перше велике число: ";
    std::cin >> line;
    IntCreate(line, num1);
    output(num1,line);
    std::cout << "\n¬вед≥ть друге велике число: ";
    std::cin >> line;
    IntCreate(line, num2);
    output(num2,line);
    std::cout << "\n¬вед≥ть функц≥ю (+,-,*,/): ";
    std::cin >> choice;
    if(choice == '+'){ sum(num1,num2,res);}
    
}