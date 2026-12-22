#include <stdio.h>
#include <stdlib.h>


int main(void){
FILE *f=fopen("donnees.txt", "w");
char lettres[]={'a', 'b', 'c', '\0'};
for(int i=0;i<3;i++){
fprintf(f, "%d %c\n", i, lettres[i]);
}
fclose(f);

return 0;
}
