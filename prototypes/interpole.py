#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Created on Sun Oct  4 12:53:36 2026

@author: victordebanne
"""

import math as m
import matplotlib.pyplot as plt

def linear_interp(a, b, steps):
    total_steps = steps + 1
    A = (b - a)/total_steps
    B = a
    out = [0 for i in range(total_steps + 1)]
    for i in range(total_steps):
        out[i] = A * i + B
    out[-1] = b
    return out

def exp_interp(a, b, steps, k):
    total_steps = steps + 1
    I = 1
    if a > b : I = -1
    A = a * (I * (k - 1) + 1)
    B = I * (a * (1 - k))
    C = 1 + abs(b - a)/ (a * (1 - k))
    out = [0 for i in range(total_steps + 1)]
    for i in range(total_steps):
        out[i] = A + B * C ** (i / total_steps)
    out[-1] = b
    return out
    
def interp(a, b, steps, function, k):
    if a < 0 or b < 0:
        raise ValueError("a et b doivent être > 0")
    
    if function == "linear":
        return linear_interp(a, b, steps)
    if function == "exp":
        return exp_interp(a, b, steps, k)
    
def chord_interp(u, v, steps, function, k = 0):
    if len(u) != len(v) : 
        raise ValueError("u et v doivent être de la même dimension")
    n = len(u)
    M = []
    for i in range(n):
        M.append(interp(u[i], v[i], steps, function, k))
    return M
    
V = [1, 3, 4, 7, 20, 10]

U = [15, 19, 25, 35, 48, 60]

M = chord_interp(U, V, 5, "exp", k = 0.5)

for i in range(len(M)):
    for j in range(len(M[0])):
        plt.scatter(j, M[i][j])
        
plt.show()
        