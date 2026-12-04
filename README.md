# Interpole

Interpole est un logiciel en lignes de commandes interprétées. Il permet d'associer à un accord de départ et un accord d'arrivée, un ensemble d'accords intermédiaires suivant un certain nombre de règles définies par l'utilisateur. 

## Aperçu

### 1. interface 

```bash
bienvenu dans INTERPOLE, l'interpolateur d'accords.
__________________________________________________

q sert à quitter le programme. 
> chord1 = [36, 47, 58], chord2 = [38, 42, 51], steps = 4, function = exp, k = 0.5, modein = midi, modeout = midi
[36.000000 36.383322 36.774808 37.174630 37.582967 38.000000 ]
[47.000000 46.075636 45.114913 44.116400 43.078610 42.000000 ]
[58.000000 56.718394 55.380150 53.982765 52.523625 51.000000 ]
> ...
```

### 2. résultat  

![image](docs/graph1.png)

## Motivation

Interpole vise a être un outil utilisable par des compositeurs qui ne sont pas programmeurs. Il s'agit à la fois de cet outil en ligne de commandes, mais aussi d'un document mathématique explicant les géométries d'interpolations concaves et convexes pour deux ensemble de points de départ et d'arrivée. 

L'objectif est de pouvoir composer des suites d'accords interpolées, par des règles de concavité, convexité, de raideur et de fonctions particulières. 

Le document mathématique détaille l'implémentation possible dans d'autres programmes, comme Max/MSP. Travail que je pourrai faire dans un second temps. 

## Installation

**nécessite gcc**

```bash
git clone https://github.com/victordebanne/Interpole
cd Interpole 
make
```

## Utilisation

```bash
./bin/program 
```

L'utilisation est détaillée au lancement du programme. l'utilisateur doit entrer l'accord de départ et l'accord d'arrive entre crochets, le nombre d'accord intermédiaires désirés, la fonction utilisée pour l'interpolation, la raideur de la fonction utilisée et les modes d'entrées et de sorties. Seuls les accords en norme MIDI sont exigés à l'entrée de la commande. l'ordre n'importe pas, les espaces n'importent pas. Les arguments doivent être séparés par une virgule. Le nom de l'argument et sa valeur doivent être séparés par le signe '$=$'. 

L'interpolation logarithme n'as pas été implémentée dans le programme. 



## Fonctionnement

Le fonctionnement est détaillé dans la note mathématique de `docs/`

L'algorithme repose sur les interpolation des différentes orbites de l'exponentielle en tenant compte des domaines de définition impliquée par une raideur ajustable que j'appelle $k$. 

on définit quatre fonctions d'interpolation, pour $e^x, -e^x, e^{-x}$ et $-e^{-x}$ : 

$$
h(x)=kp_1+p_1(1-k)\left[ \frac{p_2-kp_1}{p_1(1-k)} \right]^{\frac{x}{n}}\\
i(x)=kp_1 + p_1(1-k)\left[ \frac{kp_1 - p_2}{p_1(k-1)} \right]^{\frac xn}\\
j(x)=kp_2 + (p_1 - kp_2)\left[ \frac{p_1 - kp_2}{p_2(1-k)} \right]^{\frac {-x}n}\\
l(x)=kp_2 + (p_1 - kp_2)\left[ \frac{kp_2 - p_1}{p_2(k-1)} \right]^{\frac {-x}n}\\
$$

et quatre fonctions défnies par morceaux, respectant les combinatoires données par $\{\text{concave}, \text{convexe}\}$ : 

$$
\begin{aligned}
&F_1(x) = \begin{cases}h(x), p_1<p_2\\i(x),p_1\ge p_2\end{cases}
&F_2(x) = \begin{cases}h(x), p_1<p_2\\j(x),p_1\ge p_2\end{cases}\\ \\
&F_3(x) = \begin{cases}l(x), p_1<p_2\\i(x),p_1\ge p_2\end{cases}
&F_4(x) = \begin{cases}l(x), p_1<p_2\\j(x),p_1\ge p_2\end{cases}\\
\end{aligned}
$$

## Défauts identifiés : 
- problème d'identification des nombres négatifs
- problème de gestion des arguments vides 
- pas de vérification de la nature de l'identificatuer de l'octave
- adopter la convention MIDI de l'octave (arbtraire ici, sans accéptation du 0)



