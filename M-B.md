[Projet qui succède chronologiquement à la déscente de gradient mais qui le précède dans une application à venir](descente-gradient.md)\
$\underline{Débuté\ le\ 23/11/2026}$:

On modélise un vent solaire (idée de Gemini pour avoir un gaz d'électrons chauds soit un plasma).

Le rayon du soleil est $R_{\odot }$ est d'environ 696 340 km.

Les données utilisées dans la section suivante sont à appronfondir/démontrer:

- On considère que le Soleil émet des vents solaires de manière isotrope.

- On choisit une boite fixe de côté $L \sim 1m$, éloignée de 1 milliard de kilomètre du Soleil (les harmoniques sphériques ont trop compliquées à calculer pour le moment).

- A 1 milliard de km du centre du Soleil, la densité d'électron est $1.1\times10^{5} e^{-}.m^{-3}$, ce qui donne ~N=$1.1\times10^{5}e^{-}$.
- Avant de traiter les problématiques de changements de référentiel, on fait la première approximation suivante: 
On observe le système pendant un temps assez court pour considérer les électrons comme dans un référentiel fixe.
---
Modélisation classique/quantique (semi-classique ici ?):
- Pour modéliser le flux continu d'électrons, on se place dans l'approximation de Born-Von Karmann.
- Les nombres quantiques nuls étant alors permis, on obtient un niveau d'énergie minimal nul.
- Boite de côté $L \sim 1m$ qui contient N=$1.1\times10^{5}e^{-}$.
- On a T=37000K.
- Les électrons sont modélisables en première approche comme un gaz parfait d'électrons sans interactions entre eux.
- La présence de protons considérés immobiles neutralisent les charges et annulent la répulsion coulombienne.

---
Paramètres/équations connus lors de la génération de l'échantillon:
- Nombre d'électrons: $N$
- Volume du système: $V = L^{3}$
- La température du système: $T$
  -  En découle l'énergie totale du système: $U=N \times \frac{3}{2} \times k_B \times T$
-  Le niveau d'énergie minimal (ici $E_{min}=0$ eV dans BvK)
-  La fonction de densité d'état: $\rho$
-  -  La fonction de répartition des niveaux d'énergie: $f_{MB}$
---
$\underline{Procédure \ de \ génération}:$
- Il faut avant tout déterminer $\mu$, $\Delta E$  et $E_{max}$:
  - On détermine $\mu$ en utilisant l'équation continue (on majore donc la somme des états par l'intégrale):
    - On a $N\propto\sum_{i=0}^{+\infty} \sqrt{E} e^{-\beta \mu} \leqslant \int_{0}^{+\infty}\sqrt{E} e^{-\beta \mu}dE$. Après inversion et intégration on obtient: $\mu\leqslant-\frac{1}{\beta}\times\ln(\frac{8\pi\sqrt{2m}}{\hslash³(\frac{\pi}{2})³N})$
  - On aura ensuite besoin du pas $\Delta E$ pour obtenir l'énergie maximale à considérer par algorithme du point fixe (on tente la récursivité soyons fous).
    - Pour déterminer $\Delta E$, on s'inspire de l'idée de résolution du pic, ne pouvant appliquer le raisonnement d'approximation de la courbe jusqu'à $E_{max}$, on choisit intègre une partie de la courbe en prenant son maximum comme point central, on utilise la méthode d'approximation du point milieu avec $a\approx \frac{E_i}{2} \ tq\ N(E_i)\approx$  $max_{E\in\R_+}(N(E))$, en CM d'informatique, j'ai trouvé rapidement (à vérifier) que ce maximum apparaît pour $E=\frac{1}{2\times\beta}$
    - On a par la suite la seconde borne (on choisit un intervalle rectangulaire centré ?): $b\approx a+max_{E\in\R_+}(N(E))$
    - On applique ensuite la variante du point milieu de la méthode des rectangles (voir nécéssités théoriques) avec un critère de précision $\alpha$ sur le pas: $|\int_{a}^{b}N(E)dE-\Delta E\sum_{k=0}^{n-1}N(E_k)|\leqslant\alpha$ avec $\Delta E=\frac{b-a}{n} \ et \ E_k=a+(k+ \frac{1}{2})\times \Delta E$.
  - Pour déterminer $E_{max}$, on choisit d'arrêter le calcul lorsque le nombre de particule occupant (par espérance) le niveau $E_{max}$ est inférieur à 1.
    - On applique la condition suivante: $N_i \leqslant \epsilon$ avec $\epsilon\lt1$ (typiquement $\epsilon \approx 0,01$ ou moins).
    - En utilisant l'expression: $N_i=f_{MB}(E_i)\times\rho(E_i)\times\Delta E$ puis en isolant le terme $E_i$ contenu dans l'exponentielle de $N_i=f_{MB}(E_i)$, on obtient l'expression de $E_i$ en fonction d'une fonction contractante appliquée à $E_i$. En définissant une suite $(E_i)_{i\in\N}$ on a:
    $$
    \begin{cases}
    E_{i+1}=-\frac{1}{\beta}\times \ln(\epsilon \times \frac{e^{-\beta\mu}}{\Delta E \times \rho(E_i)})\\
    E_0=U=\frac{3}{2} \times k_B \times T
    \end{cases}
    $$
    - Pour arrêter la récursivité, on peut choisir le critère de convergence de la suite (donc while ou recursivité + pointeur ? -> Non): avec une précision $\epsilon$, on arrête de calculer les termes de la suite si $|\frac{E_{i+1}-E_i}{E_{i+1}+E_i}| \leqslant \epsilon$
- Maintenant que nous avons tous les paramètres nécéssaires à la génération de la répartition, il suffit maintenant de remplir les niveaux d'énergie, dans le cas de la statistique de Maxwell-Boltzmann, la règle du  remplissage par le bas (stabilité décroissante) ne s'applique pas (de quelle stabilité parle-t-on à 37000K ?), il faut alors procéder différement:
  - On définit les nivbeaux d'énergie de la manière suivante: un niveau $E_i$ correspond à au milieu de chaque tranche de largeur $\Delta E$.
  - On calcule le nombre de tranche $n_E$:  $n_E=\min(k\in \N/k \times \Delta E \geqslant E_{max})$, on a clairement $n_E= \lceil \frac{E_{max}}{\Delta E} \rceil$. Ici on effectue les calculs avec des doubles positifs, on peut alors écrire: $n_E= (int) E_{max}/\Delta E +1$
  - Pour calculer le nommbre de particules résidant à un niveau d'énergie $E_i$, effectue la chose suivante
    - On tire un entier $i\in[0, n_E]$ selon une loi uniforme:
    - On attribue $\lfloor N \times \rho(E_i) \times f_{MB}(E_i)\times \Delta E\rfloor$ particule au niveau i et on stocke $N- \lceil \frac{E_{max}}{\Delta E} \rceil$ dans une variable d.
    -Un fois que $\sum_{i}{}\lfloor N_i \rfloor +d\geqslant N$, on attribue, individuellement et suivant une loi uniforme chaque particule parmis les $\max(0, N- \lfloor N_i \rfloor)$ particules à un niveau d'énergie (cette étape a un double objectif: combler les trous et bruiter la répartition pour qu'elle paraisse plus naturelle).

---
Résultats du programme:
Modélisation de la répartition de 20000 particules à 37000K
![Modélisation de la répartition de 20000 particules à 37000K](20000part.png)
Modélisation de la répartition de 200000 particules à 37000K
![Modélisation de la répartition de 200000 particules à 37000K](200000part.png)

---
$\underline{Objectifs \ long-termes}$:
- Erreur/précision du programme ?
- possibilité de mélanger approx du continuum et discrétisation
- Modularité (headers ...)
- Orgnaisation du graphe des liens logiques avec note centrale (séparer ce fichier)
- Affichage
- Se former sur les intégrales de Gauß
---
$\underline{Nécéssités\ théoriques}$:
Théorème du point fixe:
Je résume ici un article du magazine tangente: https://tangente-mag.com/articles/glossaire-methode-dapproximation-du-point-fixe

Soit $f$ une fonction continue en un point $\alpha$, $\alpha$ est un point fixe de $f$ si $f( \alpha )=\alpha$.

Les conditions de Banach pour l'application du théorème du point fixe sont les suivantes:
  - Il faut se placer sur un espace $\underline{complet}$ (pour la distance utilisée) qu'on appelle D.
  - Il faut que $f(D) \subset D$.
  - Il faut que $f$ soit contractante, soit lipschitzienne de constante de Lipschitz inférieure à 1 (lien avec l'inégalité des accroissements finis).


Sur un fermé de $\R$, en utilisant les distances usuelles, celles-ci sont vérifiées.
Concrètement, afin de trouver le point fixe, on reinjecte successivement les valeurs trouvées dans la fonction.

---

https://femto-physique.fr/physique_statistique/approximation-MB.php

https://www.f-legrand.fr/scidoc/docmml/sciphys/physistat/boltzmann/boltzmann.html

Un Fermion peut être interprêté comme une particule dont la fonction d'onde est antisymétrique

Règle empirique (Scott / Freedman-Diaconis)

Pas utilisé ici mais à revoir Poisson comme limite d'une loi Binomiale:
https://www.excellence-maths.fr/ressource/loi-de-poisson/

Probabilité en C de zero:
https://www.cec.uchile.cl/cinetica/pcordero/MC_libros/NumericalRecipesinC.pdf


Formules de quadrature et approximations d'intégrales:
https://fr.wikipedia.org/wiki/Fonction_d%27erreur

https://www.unige.ch/~hairer/poly/chap1.

Dans ce polycopié, N designe le nombre de tranche, les $b_i$ sont les poids associés à chaque points.

On distingue donc trois "niveaux": 
- L'intervalle sur lequel on veut intégrer ici $[a; b]$
- Les sous intervalles (les "tranches")
- Le nombre d'étage $s$ ou le nombre de points par intervalle, celui-ci est constant dans les algorithmes standards 

Dans la méthode des rectangles avec points milieux, $s$ vaut 1, on cherche à ajuster $N$; $a$ et $b$ sont déterminés suivant la méthode décrite plus haut.

Dans le cas ici présent, on utilise les polynômes de Legendre (premier cas du cours plus haut), ceux-ci sont définis ainsi:

$\forall n \geqslant 0, P_n(x) = \frac{1}{2^n n!} \frac{\mathrm{d}^n}{\mathrm{d}x^n}\left[(x^2 - 1)^n\right]$

ou encore:

$$
\begin{cases}
P_0(x)=1\\
P_1(x)=x\\
\forall n \geqslant 2, (n + 1)P_{n+1}(x) = (2n + 1)x P_n(x) - n P_{n-1}(x)
\end{cases}
$$

Ils ont en particulier les propriétés suivantes:
//A faire
Dans le cas ici-présent, la méthode du point milieu implique que $s=1$, le polynome d'approximation est donc $P_1(X)=X$

On a pour erreur (voir p.8): 
$|err|=h² \cdot (b-a) \cdot \frac{1}{24} \cdot max_{x \in [a;b]}|f''(x)|=\frac{(b-a)³}{N²} \cdot \frac{1}{24} \cdot max_{x \in [a;b]}|f''(x)|$


Plein de choses à ajouter notamment sur les corrections, il faut savoir qu'un bruit de comptage suit une loi de Poisson ici en $\sqrt{N_i}$

----
A mettre en forme:\
Regardez votre condition de remise à zéro dans la boucle while :
l++;
if((l + 0.5) * Delta_E > E_max) l = 0;
Utilisez le code avec précaution.
Prenons un exemple concret où E_max / Delta_E = 15.6 :
1. Avec n_tranche = (int)ceil(15.6) = 16, votre tableau a des indices de 0 à 15.
2. Quand l vaut 15 : (15 + 0.5) * Delta_E = 15.5 * Delta_E.
3. Comme 15.5 < 15.6, la condition (l + 0.5) * Delta_E > E_max est fausse !
4. Au tour suivant, l passe à 16 — ce qui est déjà l'indice n_tranche (donc votre + 1 dans calloc(n_tranche + 1, ...) vous sauve de justesse).
En revanche, si vous écrivez :
c
n_tranche = (int)ceil(E_max / Delta_E) + 1;