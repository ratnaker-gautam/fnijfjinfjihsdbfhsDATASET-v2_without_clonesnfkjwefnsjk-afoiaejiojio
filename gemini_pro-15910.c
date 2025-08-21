//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: Claude Shannon
//Claude Shannon Style Digital Signal Processing
#include<stdio.h>
#include<complex.h>
#include<math.h>

//Complex Multiplication
complex double cmul(complex double a, complex double b){
    return creal(a)*creal(b) - cimag(a)*cimag(b) + I*(creal(a)*cimag(b) + cimag(a)*creal(b));
}

//Complex Conjugate
complex double cconj(complex double a){
    return creal(a) - I*cimag(a);
}

//Discrete Fourier Transform
complex double *DFT(complex double *x,int N){
    complex double *X = malloc(N * sizeof(complex double));
    for(int k=0;k<N;k++){
        for(int n=0;n<N;n++){
            X[k] += x[n] * cexp(-2*I*M_PI*k*n/N);
        }
    }
    return X;
}

//Inverse Discrete Fourier Transform
complex double *IDFT(complex double *X,int N){
    complex double *x = malloc(N * sizeof(complex double));
    for(int n=0;n<N;n++){
        for(int k=0;k<N;k++){
            x[n] += X[k] * cexp(2*I*M_PI*k*n/N);
        }
        x[n] /= N;
    }
    return x;
}

//Convolution
complex double *conv(complex double *x,complex double *h,int N){
    complex double *y = malloc(2*N * sizeof(complex double));
    for(int n=0;n<2*N;n++){
        y[n] = 0;
        for(int k=0;k<N;k++){
            if(n-k>=0 && n-k<N){
                y[n] += x[k] * h[n-k];
            }
        }
    }
    return y;
}

//Autocorrelation
complex double *autocorr(complex double *x,int N){
    complex double *r = malloc(N * sizeof(complex double));
    for(int n=0;n<N;n++){
        r[n] = 0;
        for(int k=0;k<N;k++){
            if(n-k>=0 && n-k<N){
                r[n] += conj(x[k]) * x[n-k];
            }
        }
    }
    return r;
}

//Cross-Correlation
complex double *crosscorr(complex double *x,complex double *y,int N){
    complex double *r = malloc(2*N * sizeof(complex double));
    for(int n=0;n<2*N;n++){
        r[n] = 0;
        for(int k=0;k<N;k++){
            if(n-k>=0 && n-k<N){
                r[n] += conj(y[k]) * x[n-k];
            }
        }
    }
    return r;
}

//Power Spectral Density
double *PSD(complex double *X,int N){
    double *P = malloc(N * sizeof(double));
    for(int k=0;k<N;k++){
        P[k] = cabs(X[k])*cabs(X[k])/N;
    }
    return P;
}

//Cepstrum
complex double *cepstrum(complex double *X,int N){
    complex double *C = malloc(N * sizeof(complex double));
    complex double *logX = malloc(N * sizeof(complex double));
    for(int k=0;k<N;k++){
        logX[k] = clog(X[k]);
    }
    C = IDFT(logX,N);
    return C;
}

int main(){
    //Input Signal
    int N = 1024;
    complex double *x = malloc(N * sizeof(complex double));
    for(int n=0;n<N;n++){
        x[n] = sin(2*M_PI*100*n/N);
    }
    //Impulse Response
    int M = 128;
    complex double *h = malloc(M * sizeof(complex double));
    for(int n=0;n<M;n++){
        h[n] = 0.5*sin(2*M_PI*50*n/M);
    }
    //DFT of Input Signal
    complex double *X = DFT(x,N);
    //DFT of Impulse Response
    complex double *H = DFT(h,M);
    //Convolution
    complex double *y = conv(x,h,N);
    //Autocorrelation
    complex double *r = autocorr(x,N);
    //Cross-Correlation
    complex double *c = crosscorr(x,h,N);
    //PSD
    double *P = PSD(X,N);
    //Cepstrum
    complex double *C = cepstrum(X,N);
    //Print Results
    FILE *fp = fopen("results.txt","w");
    fprintf(fp,"Input Signal:\n");
    for(int n=0;n<N;n++){
        fprintf(fp,"%f %f\n",creal(x[n]),cimag(x[n]));
    }
    fprintf(fp,"Impulse Response:\n");
    for(int n=0;n<M;n++){
        fprintf(fp,"%f %f\n",creal(h[n]),cimag(h[n]));
    }
    fprintf(fp,"DFT of Input Signal:\n");
    for(int k=0;k<N;k++){
        fprintf(fp,"%f %f\n",creal(X[k]),cimag(X[k]));
    }
    fprintf(fp,"DFT of Impulse Response:\n");
    for(int k=0;k<M;k++){
        fprintf(fp,"%f %f\n",creal(H[k]),cimag(H[k]));
    }
    fprintf(fp,"Convolution:\n");
    for(int n=0;n<2*N;n++){
        fprintf(fp,"%f %f\n",creal(y[n]),cimag(y[n]));
    }
    fprintf(fp,"Autocorrelation:\n");
    for(int n=0;n<N;n++){
        fprintf(fp,"%f %f\n",creal(r[n]),cimag(r[n]));
    }
    fprintf(fp,"Cross-Correlation:\n");
    for(int n=0;n<2*N;n++){
        fprintf(fp,"%f %f\n",creal(c[n]),cimag(c[n]));
    }
    fprintf(fp,"PSD:\n");
    for(int k=0;k<N;k++){
        fprintf(fp,"%f\n",P[k]);
    }
    fprintf(fp,"Cepstrum:\n");
    for(int n=0;n<N;n++){
        fprintf(fp,"%f %f\n",creal(C[n]),cimag(C[n]));
    }
    fclose(fp);
    return 0;
}