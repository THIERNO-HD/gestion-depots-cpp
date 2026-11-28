#include "Util.hpp"
#include <fstream>
#include <sstream>
using namespace std;

vector<Depot> tableauxDepot;
int nombreDepot = 0;

void principale()
{
    chargement();
    if (tableauxDepot.empty())
        nombreDepot = 0;
    else
    {
        Depot objet;
        objet = tableauxDepot.back();
        nombreDepot = objet.getCode();
    }

    int variable;
    do
    {
        afficher_menus();
        cout << "\n                    FAITES UN CHOIX A TRAVERS LE NUMERO ! " << endl;
        cin >> variable;
        cin.ignore();
        gestionnaire(variable);
    } while (variable != 0);
}

void chargement()
{
    ifstream fichier("donnees.txt");
    tableauxDepot.clear();
    string ligne;

    if (!fichier.is_open())
    {
        ofstream creation("donnees.txt");

        if (!creation.is_open())
        {
            cout << "Impossible de créer la base de données\n";
            exit(1);
        }
        creation.close();
    }

    Depot d;

    while (getline(fichier, ligne))
    {
        d.chargerTableau(ligne);
        tableauxDepot.push_back(d);
    }

    fichier.close();
}


void afficher_menus()
{
    system("cls");
    cout << "                 1. ENREGISTRER UN DEPOT " << endl;
    cout << "                 2. AFFICHAGE D'UN DEPOT A PARTIR DU CODE " << endl;
    cout << "                 3. RETIRER UN DEPOT " << endl;
    cout << "                 4. ENREGISTRER LES COMMISSIONS " << endl;
    cout << "                 5. ANNULER UN DEPOT " << endl;
    cout << "                 6. SUPPRIMER UN DEPOT " << endl;
    cout << "                 7. MODIFIER UN DEPOT " << endl;
    cout << "                 8. SITUATION DES DEPOTS " << endl;
    cout << "                 9. SITUATION DES RETRAITS " << endl;
    cout << "                 10. SITUATION DES COMMISSIONS " << endl;
    cout << "                 11. LISTE DE TOUS LES CODES " << endl;
    cout << "                 12. LISTE DE TOUS LES CODES RETIRES " << endl;
    cout << "                 13. LISTE DE TOUS LES CODES ANNULES  " << endl;
    cout << "                 0. QUITTER ! " << endl;
}

bool supprimerDepot(vector<Depot>& depot, int code)
{
    for (auto i = depot.begin(); i != depot.end(); ++i)
    {
        if (i->getCode() == code)
        {
            depot.erase(i);  
            return true;
        }
    }
    return false;
}

void sauvegarderDepots(vector<Depot>& depot)
{
    ofstream f("donnees.txt");
    if(!f)
    {
        cout << "ERREUR D'OUVERTURE DES DONNEES\n";
        return;
    }
    for (Depot &i : depot)
        f << i.SauvergarderObjet() << endl;
    f.close();
}

bool modifierDepot(std::vector<Depot>& depot, int code)
{
    for (auto &i : depot)
    {
        if (i.getCode() == code)
        {
            if (i.getAnnuler() || i.getRetirer())
            {
                cout << "DEPOT DEJA ANNULER OU RETIRER\n";
            }
            else
            {
                i.modifier();
                cout << "MODIFICATION REUSSIE \n";
            }
            return true;
        }
        
    }
    return false;
}

void gestionnaire(int nb)
{
    switch (nb)
    {
        case 1:
        {
            ofstream fichier {"donnees.txt", ios::app};
            system("cls");
            if (fichier.is_open())
            {
                cout << "             1. ENREGISTRER UN DEPOT " << endl;
                string nomExpediteur;
                string adressExpediteur;
                string nomBeneficiaire;
                string adressBeneficiaire;
                int numCarte_bancaire;
                double montantDeposee;
                cout << "NOM DE L'EXPEDITEUR : ";
                getline(cin, nomExpediteur);
                cout << "L'ADRESSE DE L'EXPEDITEUR : ";
                getline(cin, adressExpediteur);
                cout << "NOM DU BENEFICIAIRE : ";
                getline(cin, nomBeneficiaire);
                cout << "L'ADRESSE DU BENEFICIAIRE : ";
                getline(cin, adressBeneficiaire);
                cout << "LE NUMERO DE LA CARTE BANCAIRE : ";
                cin >> numCarte_bancaire;
                cout << "LE MONTANT A DEPOSER : ";
                cin >> montantDeposee;
                Depot d(nombreDepot, nomExpediteur, adressExpediteur, nomBeneficiaire,
                                adressBeneficiaire, numCarte_bancaire, montantDeposee);
                tableauxDepot.push_back(d);
                sauvegarderDepots(tableauxDepot);
                cout << "DEPOT EFFECTUE AVEC SUCCES \n";
                fichier.close();
                nombreDepot++;
                chargement();
            }
            else
            {
                cout << "ERREUR D'OUVERTURE DE BASE DE DONNEES\n";
                cout << "SAUVEGARDE DE DONNEES NON EFFECTUES\n";
                exit(1);
            }
            system("pause");
        }
        break;

        case 2:
        {
            system("cls");
            cout << "              2. AFFICHAGE D'UN DEPOT A PARTIR DU CODE " << endl;
            int code;
            cout << "CODE DU DEPOT A RECHERCHER : " ;
            cin >> code;
            bool trouve = false;
            for (auto &i : tableauxDepot)
            {
                if (code == i.getCode())
                {
                    trouve = true;
                    i.affiche();
                }
            }
            if (!trouve)
            {
                cout << "CODE DE DEPOT INCORRECT OU INEXISTANT !\n";
                cout << "VEILLEZ CHOISIR L'OPTION 11 POUR VOIR LES CODES\n";
            }
            system("pause");
        }
        break;

        case 3 :
        {
            cout << "                 3. RETIRER UN DEPOT " << endl;
            int code;
            cout << "CODE DU DEPOT A RETIRER : " ;
            cin >> code;
            bool trouve = false;
            for (auto &i : tableauxDepot)
            {
                if (code == i.getCode())
                {
                    trouve = true;
                    if (i.getAnnuler())
                        cout << "IMPOSSIBLE DE RETIRER UN DEPOT ANNULER\n";
                    else
                    {
                        if (i.getRetirer())
                            cout << "DEPOT DEJA RETIRER\n";
                        else
                        {
                            i.setRetirer();
                            sauvegarderDepots(tableauxDepot);
                            cout << "DEPOT RETIRER AVEC SUCCES \n";
                        }   
                    }                   
                }
            }
            if (!trouve)
            {
                cout << "CODE DE DEPOT INCORRECT OU INEXISTANT !\n";
                cout << "VEILLEZ CHOISIR L'OPTION 11 POUR VOIR LES CODES\n";
            }
            system("pause");
        }
        break;

        case 4 :
        {
            cout << "                 4. ENREGISTRER LES COMMISSIONS " << endl;
            int code;
            cout << "CODE DU DEPOT : " ;
            cin >> code;
            bool trouve = false;
            for (auto &i : tableauxDepot)
            {
                if (code == i.getCode())
                {

                    trouve = true;
                    if(i.getCommission() != 0)
                        cout << "COMMISSION DEJA ENREGISTRER\n";
                    else
                    {
                        i.setCommission();
                        sauvegarderDepots(tableauxDepot);
                        cout << "COMMISSION ENREGISTRER AVEC SUCCES \n";
                    }
                }
            }
            if (!trouve)
            {
                cout << "CODE DE DEPOT INCORRECT OU INEXISTANT !\n";
                cout << "VEILLEZ CHOISIR L'OPTION 11 POUR VOIR LES CODES\n";
            }
            system("pause");
        }
        break;

        case 5 :
        {
            cout << "                 5. ANNULER UN DEPOT " << endl;
            int code;
            cout << "CODE DU DEPOT A ANNULER : " ;
            cin >> code;
            bool trouve = false;
            for (auto &i : tableauxDepot)
            {
                if (code == i.getCode())
                {
                    trouve = true;
                    if (i.getRetirer())
                        cout << "IMPOSSIBLE D'ANNULER UN DEPOT RETIRER\n";
                    else
                    {
                        if (i.getAnnuler())
                            cout << "DEPOT DEJA ANNULER\n";
                        else
                        {
                            i.setAnnuler();
                            sauvegarderDepots(tableauxDepot);
                            cout << "DEPOT ANNULER AVEC SUCCES \n";
                        }
                    }
                }
            }
            if (!trouve)
            {
                cout << "CODE DE DEPOT INCORRECT OU INEXISTANT !\n";
                cout << "VEILLEZ CHOISIR L'OPTION 11 POUR VOIR LES CODES\n";
            }
            system("pause");
        }
        break;

        case 6 :
        {
            if(tableauxDepot.empty())
                cout << "AUCUN DEPOT ENREGISTRER  \n";
            else
            {
                cout << "                 6. SUPPRIMER UN DEPOT " << endl;
                int code;
                cout << "CODE DU DEPOT A SUPPRIMER : " ;
                cin >> code;
                if (supprimerDepot(tableauxDepot, code))
                {
                    sauvegarderDepots(tableauxDepot);
                    cout << "SUPPRESSION REUSSIE\n";
                }
                else
                {
                    cout << "CODE DE DEPOT INCORRECT OU INEXISTANT !\n";
                    cout << "VEILLEZ CHOISIR L'OPTION 11 POUR VOIR LES CODES\n";
                }
            }
            system("pause");
        }
        break;

        case 7 :
        {
            if(tableauxDepot.empty())
                cout << "AUCUN DEPOT ENREGISTRER  \n";
            else
            {
                system("cls");
                cout << "                 7. MODIFIER UN DEPOT " << endl;
                int code;
                cout << "CODE DU DEPOT A MODIFIER : " ;
                cin >> code;
                if (modifierDepot(tableauxDepot, code))
                {
                    sauvegarderDepots(tableauxDepot);
                    chargement();
                }
                else
                {
                    cout << "CODE DE DEPOT INCORRECT OU INEXISTANT !\n";
                    cout << "VEILLEZ CHOISIR L'OPTION 11 POUR VOIR LES CODES\n";
                }
            }
            system("pause");
        }
        break;

        case 8 :
        {
            if (tableauxDepot.empty())
                cout << "AUCUN DEPOT ENREGISTRE\n";
            else
            {
                system("cls");
                cout << "                 8. SITUATION DES DEPOTS " << endl;
                int depot_retire = 0;
                int depot_annule = 0;
                int depot = 0;
                int depot_total = 0;
                for (auto &i : tableauxDepot)
                {
                    if(i.getAnnuler())
                        ++depot_annule;
                    else if(i.getRetirer())
                        ++depot_retire;
                    else
                        ++depot;
                }
                depot_total = depot_annule + depot_retire + depot;
                if (depot_annule > 0)
                {
                    cout << "\t\t\tDEPOTS ANNULES : " << depot_annule << endl << endl;
                    for (auto &i : tableauxDepot)
                        if (i.getAnnuler())
                        {
                            i.affiche();
                            cout << "--------------------------------------------------\n";
                        }
                }
                if (depot_retire > 0)
                {
                    cout << "\t\t\tDEPOTS RETIRES : " << depot_retire << endl << endl;
                    for (auto &i : tableauxDepot)
                        if (i.getRetirer())
                        {
                            i.affiche();
                            cout << "--------------------------------------------------\n";
                        }
                }
                if (depot > 0)
                {
                    cout << "\t\t\tDEPOTS NON ANNULES ET NON RETIRES : " << depot << endl << endl;
                    for (auto &i : tableauxDepot)
                        if (!i.getAnnuler() && !i.getRetirer())
                        {
                            i.affiche();
                            cout << "--------------------------------------------------\n";
                        }
                }            
            }
            system("pause");
        }
        break;

        case 9 :
        {
            cout << "                 9. SITUATION DES RETRAITS " << endl;
            if (tableauxDepot.empty())
                cout << "BASE DE DONNEE VIDE \n";
            else
            {
                bool trouve = false;
                for (auto &i : tableauxDepot)
                    if (i.getRetirer())
                    {
                        trouve = true;
                        i.affiche();
                        cout << "--------------------------------------------------\n";
                    }      
                if (!trouve)
                    cout << "AUCUN RETRAIT ENREGISTRER \n";
            }
            system("pause"); 
        }
        break;

        case 10 :
        {
            cout << "                 10. SITUATION DES COMMISSIONS " << endl;
            if (tableauxDepot.empty())
                cout << "BASE DE DONNEE VIDE \n";
            else
            {
                for (auto &i : tableauxDepot)
                {
                    cout << "DEPOT : " << i.getCode() << endl;
                    cout << "COMMISSION : " << i.getCommission() << endl;
                    cout << "--------------------------------------------------\n";
                }
            }
            system("pause"); 
        }
        break;

        case 11 :
        {
            cout << "                 11. LISTE DE TOUS LES CODES " << endl;
            if (tableauxDepot.empty())
                cout << "AUCUN DEPOT ENREGISTRE \n";
            else
            {
                for (auto &i : tableauxDepot)
                    cout << "DEPOT : " << i.getCode() << endl;
            }
            system("pause");
        }
        break;

        case 12 :
        {
            cout << "                 12. LISTE DE TOUS LES CODES RETIRES" << endl;
            if (tableauxDepot.empty())
                cout << "AUCUN DEPOT ENREGISTRE \n";
            else
            {
                bool trouve = false;
                for (auto &i : tableauxDepot)
                    if (i.getRetirer())
                    {
                        trouve = true;
                        cout << "DEPOT : " << i.getCode() << endl;
                    }
                if (!trouve)
                    cout << "AUCUN RETRAIT EFFECTUE \n";
            }
            system("pause");
        }
        break;

        case 13 :
        {
            cout << "                 13. LISTE DE TOUS LES CODES ANNULES" << endl;
            if (tableauxDepot.empty())
                cout << "AUCUN DEPOT ENREGISTRE \n";
            else
            {
                bool trouve = false;
                for (auto &i : tableauxDepot)
                    if (i.getAnnuler())
                    {
                        trouve = true;
                        cout << "DEPOT : " << i.getCode() << endl;
                    }
                if (!trouve)
                    cout << "AUCUN DEPOT ANNULE \n";
            }
            system("pause");
        }
        break;

        case 0 :
        {
            cout << "AU REVOIR !\n";
        }
        break;

        default:
        {
            cout << "OPTION INVALIDE " << endl;
            system("pause");
        }
        break;
    }
}