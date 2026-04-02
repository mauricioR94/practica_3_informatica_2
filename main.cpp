#include <iostream>
using namespace std;

#include "rle.h"
#include "lz78.h"
int main()
{
    cout<<"---------------RLE--------------------"<<endl;
  /*  string input;
    cout<< "ingrese una cadena de caracteres ";
    cin >> input;
    cout<<"el resultado es "<<rleCompress(input)<<endl;
  */

    char* input = new char[100];
    cout <<"ingrese una cadena de caracteres: "<<endl;
    cin >> input;

    cout<<"el resultado es: "<<rleCompressPtr(input)<<endl;
    delete[]input;

    cout<<"---------------LZ78------------"<<endl;

    char text2[] = "ABAABABAABBBBBBBBB";

    cout << "Texto original: " << text2 << endl;

    compressLZ78(text2);
    return 0;
}
