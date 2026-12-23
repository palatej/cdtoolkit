#include <Rcpp.h>
#include "cdrandom.h"
#include "sequence.h"
using namespace Rcpp;

// This is a simple example of exporting a C++ function to R. You can
// source this function into an R session using the Rcpp::sourceCpp
// function (or via the Source button on the editor toolbar). Learn
// more about Rcpp at:
//
//   http://www.rcpp.org/
//   http://adv-r.had.co.nz/Rcpp.html
//   http://gallery.rcpp.org/
//

// [[Rcpp::export]]
NumericVector random(int n, long seed=0) {
    NumericVector v(n);

    uint64_t s=seed;
    if (seed ==0)
        s=time(NULL);

    CRND::Xoschiro128 rnd(s);

    for (int i=0; i<n; ++i){
        v[i]=rnd.nextDouble();
    }

    return v;
}

// [[Rcpp::export]]
int size(){
    long double*a=new long double[100];
    NUMCPP::Sequence<long double> A(a, 100, 1);
    A.rand();
    return sizeof(long double);
}

// You can include R code blocks in C++ files processed with sourceCpp
// (useful for testing and development). The R code will be automatically
// run after the compilation.
//

/*** R
timesTwo(42)
*/

