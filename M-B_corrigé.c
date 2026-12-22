        #include <stdio.h>
        #include <stdlib.h>
        #include <math.h>
        #include <time.h>

        #define L 100e-9
        #define N 200000
        #define m 9.1093837e-31
        #define kb 1.38e-23     
        #define T 37e3
        #define e 1.6e-19
        #define pi 3.14159265358979323846
        #define h 6.62607015e-34 

        //Cet algorithme a pour but de modéliser la répartition de Maxwell-Boltzmann d'un gaz d'électrons à 37000K (~Vent solaire)

        double dens(double E_i){    
            double r=4.0*pi*L*L*L*pow(2.0 * m, 1.5) / (h * h * h)*sqrt(E_i);
            return r;
        }
        double det_N_i(double E_i, double mu, double Delta_E){
            return dens(E_i)*exp((-E_i+mu)/(kb*T))*Delta_E;
        }

        void det_Delt_E(double a, double b,double prec, double mu, double *Delta_E){
                double C=4.0*pi*L*L*L*pow(2.0 * m, 1.5)/ (h * h * h)*exp(mu/(kb*T));
                double x0=1.97569*kb*T;
                double fmax=fabs(-1.0/4.0*pow(x0,-3.0/2)-pow(x0,-0.5)/(kb*T)+pow(kb*T, -2.0)*pow(x0,0.5))*exp(-x0/(kb*T));
                *Delta_E=pow(24.0*prec/(fmax*C*(b-a)),1.0/2);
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
            double b=30.0/2.0*kb*T;
            double Delta_E=(b-a)/n_tranche;
            det_Delt_E(a, b, 0.01, mu, &Delta_E);
            //Détermination de E_max:
            double E_max=det_E_max(1e-6, mu, Delta_E);
            n_tranche=(int)(E_max/Delta_E)+1;
            //Initialisation des tableaux et génération
            double *E_i=calloc(n_tranche+1, sizeof(double));
            if(E_i==NULL) {printf("erreur d'alloc E_i"); return 0;}
            unsigned long long int *N_i=calloc(n_tranche+1, sizeof(unsigned long long int));
            if(N_i==NULL) {printf("erreur d'alloc N_i"); return 0;}
            double d=0;
            int N_att=0;
            int l=0;
            double temp=0;
            for(int i=0; i<n_tranche;i++){
                E_i[i]=(i+0.5)*Delta_E;
            }
            /*while(N_att+d<N&&nb_visite<n_tranche){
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
            */
            while(N_att+d<N){
                temp=det_N_i((l+0.5)*Delta_E, mu, Delta_E);
                N_i[l]+=(int)det_N_i((l+0.5)*Delta_E, mu, Delta_E);
                int ajout=(int)temp;
                d+=temp-ajout; 
                N_att+=ajout;
                l++;
                if((l+0.5)*Delta_E>E_max) l=0;
            }
            int N_a_att=fmax(0, N-N_att);
            l=0;
            while(N_a_att>0){
                N_i[l]+=1;
                N_a_att-=1;
                l++;
            }
            //Ecriture des donnees
            FILE *f=fopen("donnees200000.txt","w");
            fprintf(f, "%d,%s\n", n_tranche, "nb de niveaux E_i");
            for(int i=0;i<n_tranche;i++){
                fprintf(f, "%e,%lld\n", E_i[i], N_i[i]);
            }
            fprintf(f, "%e,%s\n", E_max, "Emax");
            fprintf(f, "%e,%s\n", U, "<U>sys");
            fclose(f);
            free(E_i);
            free(N_i);
            return 0;
        }