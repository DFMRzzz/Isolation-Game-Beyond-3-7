"""Exact rational certificate. No float comparison enters the proof."""
from fractions import Fraction as Q
x, a = Q(1000,11001), Q(107,500)
u = 1+a
v = (u*u+1+x*x)/2
w = (v*v+1+x*x)/2
b = u*v*w
F = b*b+1+3*x*x-2*a/x
Fp = 2*b*(v*w+u*u*w+u*u*v*v)-2/x
assert F > Q(3,2000)
assert -Q(3,500) < Fp < 0
assert F - Fp**2/4 > 0
print("x",x,"a",a)
print("F",F,"\nF'",Fp,"\nF-F'^2/4",F-Fp**2/4)
print("PASS reciprocal =",1/x)
