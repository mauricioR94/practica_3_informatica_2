#include <iostream>
#include <string>
using namespace std;


string rleCompress(const string& input){
    string result = ""; //crea cadena vacia donde se guardara el resultado
    int count = 1;

    for(int i=0;i < input.length();i++){
        if(i+1 < input.length() && input[i]==input[i+1]){
            count++;
        }
        else{
            result += input[i];
            result += to_string(count); //Convierte el número count a texto y lo concatena al resultado.
            count=1;



        }
    }

    return result;
}


string rleCompressPtr(const char* input) {
    string result = "";
    int count = 1;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            result += input[i];
            result += to_string(count);//Convierte el número count a texto y lo concatena al resultado.
            count = 1;
        }
    }
    return result;
}


string rleDecompressPtr(const char* input) {
    string result = "";

    for (int i = 0; input[i] != '\0'; i++) {
        char charActual = input[i];
        i++;

        int count = 0;

        // se usa while por so el numero es de dos cifras
        while (input[i] != '\0' && isdigit(input[i])) {
            count = count * 10 + (input[i] - '0');  // convertir el char  ----> int
            i++;
        }

        for (int j = 0; j < count; j++) {
            result += charActual;
        }

        i--;//me devuleve el caracter que aumento en en while para saber si era de dos cifras
    }
    return result;
}





