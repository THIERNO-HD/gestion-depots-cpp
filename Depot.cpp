#include "Depot.hpp"
#include <fstream>
#include <sstream>
using namespace std;

Depot::Depot(int n, string nomExpediteur, string adressExpediteur, string nomBeneficiaire, 
    string adressBeneficiaire, int numCarte_bancaire, double montantDeposee)
{
    this->code = ++n;
    this->nomExpediteur = nomExpediteur;
    this->adressExpediteur = adressExpediteur;
    this->nomBeneficiaire = nomBeneficiaire;
    this->adressBeneficiaire = adressBeneficiaire;
    this->numCarte_bancaire = numCarte_bancaire;
    this->montantDeposee = montantDeposee;
    this->commission = 0;
    this->montantPayable = this->montantDeposee + this->commission;
    this->annuler = false;
    this->retirer = false;
}

int Depot::getCode()
{
    return this->code;
}

void Depot::affiche()
{
    cout << "Code : " << this->code << endl; 
    cout << "EXPEDITEUR : " << this->nomExpediteur << endl;
    cout << "ADRESSE DE L'EXPEDITEUR : " << this->adressExpediteur << endl;
    cout << "BENEFICIAIRE : " << this->nomBeneficiaire << endl;
    cout << "ADRESSE DU BENEFICIAIRE : " << this->adressBeneficiaire << endl;
    cout << "MONTANT DEPOSE : " << this->montantDeposee << endl;
    cout << "COMMISSION : " << this->commission << endl;
    if (this->annuler)
        cout << "DEPOT ANNULER\n";
    if(this->retirer)
        cout << "DEPOT RETIRER\n";
}

string Depot::SauvergarderObjet()
{
    ostringstream objet_texte;
    objet_texte << this->code << "|" << this->nomExpediteur << "|" << this->adressExpediteur
                << "|" << this->nomBeneficiaire << "|" << this->adressBeneficiaire << "|"
                << this->numCarte_bancaire << "|" << this->montantDeposee << "|" << this->commission
                << "|" << this->montantPayable << "|" << this->annuler << "|" << this->retirer;
    return objet_texte.str();            
}

void Depot::chargerTableau(const string & texte)
{
    istringstream iss(texte);
    string champ;
    getline(iss, champ, '|');
    this->code = stoi(champ);
    getline(iss, champ, '|');
    this->nomExpediteur = champ;
    getline(iss, champ, '|');
    this->adressExpediteur = champ;
    getline(iss, champ, '|');
    this->nomBeneficiaire = champ;
    getline(iss, champ, '|');
    this->adressBeneficiaire = champ;
    getline(iss, champ, '|');
    this->numCarte_bancaire = stoi(champ);
    getline(iss, champ, '|');
    this->montantDeposee = stod(champ);
    getline(iss, champ, '|');
    this->commission = stod(champ);
    getline(iss, champ, '|');
    this->montantPayable = stod(champ);
    getline(iss, champ, '|');
    this->annuler = stoi(champ);
    getline(iss, champ, '|');
    this->retirer = stoi(champ);
}

void Depot::setAnnuler()
{
    this->annuler = true;
}

void Depot::setRetirer()
{
    this->retirer = true;
}

void Depot::setCommission()
{
    this->commission = this->montantDeposee * 0.02;
    this->montantPayable = this->montantDeposee + this->commission;
}

bool Depot::getRetirer()
{
    return this->retirer;
}

bool Depot::getAnnuler()
{
    return this->annuler;
}

double Depot::getCommission()
{
    return this->commission;
}

void Depot::modifier()
{
    cout << "NOM DE L'EXPEDITEUR : ";
    cin.ignore();
    getline(cin, this->nomExpediteur);
    cout << "L'ADRESSE DE L'EXPEDITEUR : ";
    getline(cin, this->adressExpediteur);
    cout << "NOM DU BENEFICIAIRE : ";
    getline(cin, this->nomBeneficiaire);
    cout << "L'ADRESSE DU BENEFICIAIRE : ";
    getline(cin, this->adressBeneficiaire);
    cout << "LE NUMERO DE LA CARTE BANCAIRE : ";
    cin >> this->numCarte_bancaire;
    cout << "LE MONTANT A DEPOSER : ";
    cin >> this->montantDeposee;
    this->commission = 0;
    this->montantPayable = this->montantDeposee;
}
