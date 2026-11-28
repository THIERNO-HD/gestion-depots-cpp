#ifndef __DEPOT__
    #define __DEPOT__
        #include <iostream>
        #include <string>
        

        class Depot
        {
            private:
                int code;
                std::string nomExpediteur;
                std::string adressExpediteur;
                std::string nomBeneficiaire;
                std::string adressBeneficiaire;
                int numCarte_bancaire;
                double montantDeposee;
                double montantPayable;
                double commission;
                bool annuler;
                bool retirer;
                
            public:
                Depot() = default;
                Depot(int n, std::string nomExpediteur, std::string adressExpediteur, std::string nomBeneficiaire, std::string adressBeneficiaire, int numCarte_bancaire, double montantDeposee);
                int getCode();
                void affiche();    
                std::string SauvergarderObjet();
                void chargerTableau(const std::string & texte);
                void setAnnuler();
                void setRetirer();
                void setCommission();
                double getCommission();
                bool getRetirer();
                bool getAnnuler();
                void modifier();
        };
#endif