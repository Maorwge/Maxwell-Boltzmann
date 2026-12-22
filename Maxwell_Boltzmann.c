    #include <stdio.h>
    #include <stdlib.h>
    #include <math.h>
    #include <time.h>

    #define L 100e-9
    #define N 20000
    #define m 9.1093837e-31
    #define kb 1.38e-23     
    #define T 37e3
    #define e 1.6e-19
    #define pi 3.14159265358979323846
    #define h 6.62607015e-34 

    //Cet algorithme a pour but de retrouver la répartition de Maxwell-Boltzmann d'un gaz d'électrons à 37000K (~Vent solaire)

    double dens(double E_i){
        double r=8.0*pi*L*L*L*pow(2.0 * m, 1.5) / (h * h * h)*sqrt(E_i);
        return r;
    }
/*
    void det_mu(double *p_mu){
        *p_mu=-1*kb*T*log(64*pi*sqrt(2*m)/(h*h*h*pi*pi*pi*N));
    }
*/
    double det_N_i(double E_i, double mu, double Delta_E){
        return dens(E_i)*exp((-E_i+mu)/(kb*T))*Delta_E;
    }

    void nb_niveaux(double a, double b,double prec, int *n_tranche, double mu, double *Delta_E){
        do{
            *n_tranche*=2;//Fois 2 de manière arbitraire
            *Delta_E=(b-a)/(*n_tranche);
        }while(fabs(dens(a)*exp((-a + mu)/(kb*T))*(-1/(4*a*a)-1/(kb*T*a)+1/pow(kb*T, 2.0)))*pow(b-a, 3.0)/(24.0*pow(*n_tranche, 2.0))>=prec);
    }

    double det_E_max(double prec, double mu, double Delta_E){
        double E_0= 3*kb*T/2;
        double E_1=mu-1*kb*T*log(prec/(Delta_E*dens(E_0)));
        double temp;
        while(fabs((E_1-E_0)/(E_1+E_0))>prec){
            temp=E_0;
            E_0=E_1;
            E_1=mu-1*kb*T*log(prec/(Delta_E*dens(E_0)));
        }
        return E_1;
    }

    int main(int argc, char *argv[]){
        double U=3.0/2.0*N*kb*T;
        double mu=-kb*T*log(L*L*L*2.0*pow(2.0*pi*m*kb*T/(h*h), 1.5)/N);
        //Détermination de Delta_E: 
        int n_tranche=10;
        int *p_n_tranche=&n_tranche;
        double a=kb*T/4;
        double b=30/2*kb*T;
        double Delta_E=(b-a)/n_tranche;
        nb_niveaux(a, b, 0.01, p_n_tranche, mu, &Delta_E);
        //Détermination de E_max:
        double E_max=det_E_max(1e-6, mu, Delta_E);
        //Initialisation des tableaux et génération
        double *E_i=calloc(n_tranche, sizeof(double));
        int *N_i=calloc(n_tranche, sizeof(int));
        srand(time(NULL));
        double d=0;
        int N_att=0;
        int l=0;
        double temp=0;
        int *visit=calloc(n_tranche, sizeof(int));
        int nb_visite=0;
        for(int i=0;i<n_tranche;i++){
            *(E_i+i)=(i+0.5)*Delta_E;
            visit[i]=-1;
        }
        while(N_att+d<N&&nb_visite<n_tranche){
            l=rand()%(n_tranche);
            int r=0;
            for(int j=0; j<n_tranche; j++){
            if(visit[j]==l) r=1;
            }
            if(r==0){
            temp=det_N_i((l+0.5)*Delta_E, mu, Delta_E);
            N_i[l]+=det_N_i((l+0.5)*Delta_E, mu, Delta_E);
            d+=temp-N_i[l]; 
            N_att+=N_i[l];
            visit[l]=l;
            nb_visite++;
            }
        }
        int N_a_att=fmax(0, N-N_att);
        while(N_a_att>0){
            l=rand()%(n_tranche);
            N_i[l]++;
            N_a_att--;
        }
        //Ecriture des donnees
        FILE *f=fopen("donnees.txt","w");
        fprintf(f, "%d %s\n", n_tranche, "nb de niveaux E_i");
        for(int i=0;i<n_tranche;i++){
            fprintf(f, "%e %d\n", E_i[i], N_i[i]);
        }
        fprintf(f, "%e %s\n", E_max, "Emax");
        fprintf(f, "%e %s\n", U, "<U>sys");
        fclose(f);
        free(E_i);
        free(N_i);
        free(visit);
        return 0;
    }