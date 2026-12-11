#include<oqubit.h>
int main(void){
    //A qubit with |-i>
    Qubit *q=minus_i();
    // Print the Representation of the Qubit 
    printf("\n%lf + %lf I\n",qubit_alpha_real(q),qubit_alpha_imag(q));
    printf("\n%lf + %lf I\n",qubit_beta_real(q),qubit_beta_imag(q));
    // Check whether the Qubit is Normalized , if not normalize it.
    if(qubit_is_normalized(q)){
        printf("Normalized\n");
    }
    else{
        printf("Not Normalized!\n");
        qubit_normalize(q);
    }
    // Construct a custom Qubit with any value , to check whether Normalize functions are working;
    Qubit *q1=malloc(sizeof(Qubit));
    q1->alpha=900+12*I;
    q1->beta=1232+1234*I;
    printf("\n%lf + %lf I\n",qubit_alpha_real(q1),qubit_alpha_imag(q1));
    printf("\n%lf + %lf I\n",qubit_beta_real(q1),qubit_beta_imag(q1));
    if(qubit_is_normalized(q1)){
        printf("Normalized\n");
    }
    else{
        printf("Not Normalized!\n");
        qubit_normalize(q1);
    }
    printf("\nAFTER NORMALIZATION:\n");
    printf("\n%lf + %lf I\n",qubit_alpha_real(q1),qubit_alpha_imag(q1));
    printf("\n%lf + %lf I\n",qubit_beta_real(q1),qubit_beta_imag(q1));
    // Always Free memory used by Qubit pointers to prevent memory-leak
    qubit_free(q);
    qubit_free(q1);
    return 0;
}