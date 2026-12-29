#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

double pred(double xval, long double w1, long double w2, long double w3){ 
    //Equation sous la forme f(x)=w1*x**w2*exp(w3x+b)
        return w1*pow(xval, w2)*exp(w3*xval);
}
//Par w1 on peut déterminer la dimension du système (1, 2, 3)
double MSE(long long int xval[], double yval[], long double w1, long double w2, long double w3, long long int len){
    double s=0.0;
    for(long long int i=0; i<len; i++) s+=pow(yval[i]-pred(xval[i], w1, w2, w3), 2.0);
    return s/len;
}

void grad(long long int xval[], double yval[], long double w1, long double w2, long double w3, long double *gradw1, long double *gradw2, long double *gradw3, long long int len){
    long double s1=0.0;
    long double s2=0.0;
    long double s3=0.0;
    for(long long int i=0; i<len; i++){
        s1+=(w1*pow(xval[i], w2)*exp(w3*xval[i])-yval[i])*(pow(xval[i], w2)*exp(w3*xval[i]));
        if(xval[i]!=0)
        s2+=(w1*pow(xval[i], w2)*exp(w3*xval[i])-yval[i])*(w1*exp(w3*xval[i])*pow(xval[i], w2)*log(xval[i]));
        s3+=(w1*pow(xval[i], w2)*exp(w3*xval[i])-yval[i])*(w1*pow(xval[i], w2+1)*exp(w3*xval[i]));
    }
    *gradw1=s1*2/len;
    *gradw2=s2*2/len;
    *gradw3=s3*2/len;
}



void r_data(long long int **xval, double **yval, long long int *len, double *Emax){
    FILE *f=fopen("donnees.txt", "r");
    fscanf(f, "%lld,%*s", len);
    *xval=malloc(*len*sizeof(long long int));
    *yval=malloc(*len*sizeof(double));
    for(long long int i=0; i<*len; i++){
        fscanf(f, "%lld,%lf", &((*xval)[i]), &((*yval)[i]));
    }
    fscanf(f, "%lf,%*s", Emax);
    fclose(f);
}

int main(void){
    /*
    Plutôt que d'implémenter en dur, il faut adimensionner toutes les grandeurs
    */
    double total=0.0;
    clock_t start =clock(); //On lance le décompte du temps CPU
    FILE *f=fopen("loss_t.txt", "w");
    long long int len;
    long long int *xval;
    double *yval;
    double Emax;
    r_data(&xval, &yval, &len, &Emax);
    long double echelle =1e15;
    for(int i=0; i<len;i++) yval[i]/=echelle;
    long long int n_epochs=2000;
    double *v_MSE=malloc(n_epochs*sizeof(double));
    double *v_temps=malloc(n_epochs*sizeof(double)); 
    long double lr1=0.01, lr2=0.01, lr3=0.001; 
    long double w1=1, w2=1, w3=-10e17; //Initialisation au hasard
    long double grad1, grad2, grad3;
    for(long long int j=0; j<n_epochs; j++){
        v_temps[j]=total;
        v_MSE[j]=MSE(xval, yval, w1, w2, w3, len);
        start =clock(); //On lance le décompte du temps CPU
        grad(xval, yval, w1, w2, w3, &grad1, &grad2, &grad3, len);
        w1-=lr1*grad1;
        w2-=lr2*grad2;
        w3-=lr3*grad3;
        total+=(double)(clock()-start)/CLOCKS_PER_SEC;
        fprintf(f, "%lf %lf\n", v_temps[j], v_MSE[j]);
    }
    fprintf(f, "%lf %lf\n", v_temps[n_epochs-1], v_MSE[n_epochs-1]);
    fclose(f);
    printf("w1=%Le\nw2=%Le\nw3=%Le\n", (long double)w1*echelle, w2, w3);
    return 0;
}