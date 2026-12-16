#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
using namespace std;
class Student
{
private:
    char *nume;
    string facultate;
    int varsta;
    bool esteBuget;
    int nrNote;
    float *note;

public:
    Student()
    {
        this->nume = new char[strlen("Stefi") + 1];
        strcpy(this->nume, "Stefi");
        this->facultate = "ASE";
        this->varsta = 21;
        this->esteBuget = true;
        this->nrNote = 3;
        this->note = new float[3];
        this->note[0] = 8.5;
        this->note[1] = 9;
        this->note[2] = 10;
    }

    ~Student()
    {
        delete[] this->nume;
        delete[] this->note;
    }

    friend ostream &operator<<(ostream &out, const Student &s)
    {
        out << "Nume: " << s.nume << endl;
        out << "Facultate: " << s.facultate << endl;
        out << "Varsta: " << s.varsta << endl;
        out << "Este la buget: " << s.esteBuget << endl;
        out << "Numar note: " << s.nrNote << endl;

        for (int i = 0; i < s.nrNote; i++)
        {
            out << s.note[i] << endl;
        }

        return out;
    }
    friend ofstream &operator<<(ofstream &out, const Student &s)
    {
        out << s.nume << endl
            << s.facultate << endl
            << s.varsta << endl
            << s.esteBuget << endl
            << s.nrNote << endl;
        for (int i = 0; i < s.nrNote; i++)
        {
            out << s.note[i] << endl;
        }
        return out;
    }
    friend ifstream &operator>>(ifstream &in, Student &s)
    {
        char buffer[100];
        in >> buffer;
        delete[] s.nume;
        s.nume = new char[strlen(buffer) + 1];
        strcpy(s.nume, buffer);
        in >> s.facultate;
        in >> s.varsta;
        in >> s.esteBuget;
        in >> s.nrNote;
        delete[] s.note;
        s.note = new float[s.nrNote];
        for (int i = 0; i < s.nrNote; i++)
        {
            in >> s.note[i];
        }
        return in;
    }
};

int main()
{
    // fisiere text
    /*
    int varsta = 21;
    float medie = 9.75;
    bool esteStudent = true;
    ofstream f("student.txt");
    f << varsta << endl;
    f << medie << endl;
    f << esteStudent << endl;
    f.close();

    int varstaCitita;
    float medieCitita;
    bool esteStudCitit;
    ifstream f1("student.txt");
    f1 >> varstaCitita;
    f1 >> medieCitita;
    f1 >> esteStudCitit;
    f1.close();
    cout << varstaCitita << endl << medieCitita << endl << esteStudCitit << endl;


    string facultate = "ASE";
    char* nume = new char[strlen("Stefi")+1];
    strcpy(nume, "Stefi");
    ofstream f2("student2.txt");
    f2 << facultate << endl << nume << endl;
    f2.close();
    delete[] nume;

    string facCitita;
    char buffer[100];
    ifstream f3("student2.txt");
    f3 >> facCitita;
    f3 >> buffer;
    char* numeCitit = new char[strlen(buffer)+1];
    strcpy(numeCitit, buffer);
    f3.close();
    cout << facCitita << endl << numeCitit << endl;
    delete[] numeCitit;

    int nrNote = 3;
    float* note = new float[nrNote];
    note[0] = 8.5;
    note[1] = 9;
    note[2] = 10;
    ofstream f4("note.txt");
    f4 << nrNote << endl;
    for (int i=0; i<nrNote; i++){
        f4 << note[i] << endl;
    }
    f4.close();
    delete[] note;

    int nrNoteCitite;
    ifstream f5("note.txt");
    f5 >> nrNoteCitite;
    float* noteCitite = new float[nrNoteCitite];
    for (int i=0; i<nrNoteCitite; i++){
        f5 >> noteCitite[i];
    }
    f5.close();
    cout << nrNoteCitite << endl;
    for (int i=0; i<nrNoteCitite; i++){
        cout << noteCitite[i] << endl;
    }
    delete[] noteCitite;

    Student s;
    ofstream f1("student.txt");
    f1 << s;
    f1.close();

    Student s2;
    ifstream f2("student.txt");
    f2 >> s2;
    f2.close();
    uite

    cout << s2 << endl;
    dasdada
    adsada
    dadsa
    fdsfsdf
    fsdfsdfs

   */
    
    int cantitate = 15;
    float pret = 29.5;
    bool disponibil = true;

    fstream fb1("produs.bin", ios::binary | ios::out);
    fb1.write((char*)&cantitate, sizeof(cantitate));
    fb1.write((char*)&pret, sizeof(pret));
    fb1.write((char*)&disponibil, sizeof(disponibil));
    fb1.close();

    int cantitateCitita;
    float pretCitit;
    bool dispCitit;
    fstream fb2("produs.bin", ios::binary | ios::in);
    fb2.read((char*)&cantitateCitita, sizeof(cantitateCitita));
    fb2.read((char*)&pretCitit, sizeof(pretCitit));
    fb2.read((char*)&dispCitit, sizeof(dispCitit));
    fb2.close();
    cout << cantitateCitita << endl << pretCitit << endl << dispCitit << endl;

    //fisiere binare cu char*
    //scriere
    char* produs = new char[strlen("Laptop")+1];
    strcpy (produs, "Laptop");
    fstream fb3("denumire.bin", ios::binary | ios::out);
    int lungime = strlen(produs);
    fb3.write((char*)&lungime, sizeof(lungime));
    fb3.write(produs, lungime); //atentie la asta
    fb3.close();
    delete[] produs;

    fstream fb4("denumire.bin", ios::binary | ios::in);
    fb4.read((char*)&lungime, sizeof(lungime));
    char* denumire = new char[lungime + 1];
    fb4.read(denumire, lungime);
    denumire[lungime] = '\0';
    fb4.close();

    cout << denumire << endl;
    delete[] denumire;

    char* brand = new char[strlen("Apple")+1];
    strcpy(brand, "Apple");
    fstream fb5("brand.bin", ios::binary | ios::out);
    int lungimeBrand = strlen(brand);
    fb5.write((char*)&lungimeBrand, sizeof(lungimeBrand));
    fb5.write(brand, lungimeBrand);
    fb5.close();
    delete[] brand;

    fstream fb6("brand.bin", ios::binary | ios::in);
    fb6.read((char*)&lungimeBrand, sizeof(lungimeBrand));
    char* denumireBrand = new char[lungimeBrand + 1];
    fb6.read(denumireBrand, lungimeBrand);
    denumireBrand[lungimeBrand] = '\0';
    fb6.close();

    cout << denumireBrand << endl;
    delete[] denumireBrand;

    //fisiere binare cu string
    string facultate = "Cibernetica";
    fstream f7("facultate.bin", ios::binary | ios::out);
    int lungimeFac = facultate.length();
    f7.write((char*)&lungimeFac, sizeof(lungimeFac));
    f7.write(facultate.c_str(), lungimeFac);
    f7.close();

    //citire string
    fstream f8("facultate.bin", ios::binary | ios::in);
    int lungimeCitita;
    f8.read((char*)&lungimeCitita, sizeof(lungimeCitita));
    char* aux = new char[lungimeCitita + 1];
    f8.read(aux, lungimeCitita);
    aux[lungimeCitita] = '\0';

    string facCitita = aux;
    delete[] aux;
    f8.close();
    cout << facCitita << endl;




    string oras = "Bucuresti";
    fstream fb9("oras.bin", ios::binary | ios::out);
    int lungimeOras = oras.length();
    fb9.write((char*)&lungimeOras, sizeof(lungimeOras));
    fb9.write(oras.c_str(), lungimeOras);
    fb9.close();

    fstream f10("oras.bin", ios::binary | ios::in);
    f10.read((char*)&lungimeOras, sizeof(lungimeOras));
    char* aux2 = new char[lungimeOras + 1];
    f10.read(aux, lungimeOras);
    aux[lungimeOras] = '\0';
    string orasCitit = aux2;
    delete[] aux2;
    f10.close();

    cout << orasCitit << endl;

    int nrSalarii = 4;
    float* salarii = new float[nrSalarii];
    salarii[0] = 2500.5;
    salarii[1] = 3200;
    salarii[2] = 4500.75;
    salarii[3] = 5000;  

    fstream f11("salarii.bin", ios::binary | ios::out);
    f11.write((char*)&nrSalarii, sizeof(nrSalarii));
    for (int i=0; i<nrSalarii; i++){
        f11.write((char*)&salarii[i], sizeof(salarii[i]));
    }
    f11.close();

    fstream f12("salarii.bin", ios::binary | ios::in);
    f12.read((char*)&nrSalarii, sizeof(nrSalarii));
    float* salariiCitite = new float[nrSalarii];
    for (int i=0; i<nrSalarii; i++){
        f12.read((char*)&salariiCitite[i], sizeof(nrSalarii));
    }
    f12.close();

    for (int i=0; i<nrSalarii; i++){
        cout << salariiCitite[i] << endl;
    }

    delete[] salarii;
    delete[] salariiCitite;

    
    




    return 0;
}
