/*Ce projet a été créé dans le cadre du programme 42 par rhorace.*/ 🇫🇷

<p align="center">
    <img src="images/screenshot.png" width="800">
</p>

# philo 🇫🇷

## Description  🇫🇷
C’est une implémentation du​​ Dining Philosophers Problem​​, ​​un problème classique en informatique.​

​Situation​​​
    ● N philosophes sont assis autour d’une table​
​    ●​ Il y a N fourchettes (une entre chaque philosophe)​
​    ●​ Pour manger, un philosophe doit prendre​​ deux fourchettes​
​    ●​ Les philosophes alternent entre :​
        ○ manger
        ○ dormir
        ○ penser
​    ●​ ​S’ils ne mangent pas dans un certain temps, ils meurent​

L'objectif : ​​éviter les deadlocks​​, les ​​race conditions​​,​​ et garantir une simulation correcte.​

## Contraintes 🇫🇷
1. Un thread par philosophe
    Dans main.c (lignes 24 à 30)

        pthread_create(&rules.philos[i].th, NULL, philo_routine, &rules.philos[i]);

2. Une seule fourchette par philosophe
    Dans init.c/init_forks() (lignes 28 et 29)
    Chaque fourchette est un mutex unique dans un tableau forks_mtx[n]

        rules->forks_mtx = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) * rules->n);

    Dans init_philo(), ligne 58

        rules->philos[i].left_fork_mtx = &rules->forks_mtx[i];

3. Un mutex par fourchette
    Dans routine.c (lignes 15 à 34 et lignes 36 à 40)
    Dans lock_two_forks() et unlock_two_forks()

    Le mutex est l'état de la fourchette
        ○ fourchette disponible = mutex non verrouillé
        ○ fourchette prise = mutex verrouillé par un philosophe

4. Gestion de la mort
    La mort est gérée par un thread dont la routine est monitor_routine() qui boucle et vérifie si un Philosophe est mort.
        if (now_ms() - get_last_meal(&philo[i]) > rules->die)
    Si un Philosophe meurt le monitor met stop à 1.
        set_stop(rules, 1);
    Si stop vaut 1, la boucle qui permet de faire manger les Philosophes ne s'exécute plus.
        while (!get_stop(philo->rules))

## Instructions 🇫🇷
1. Compiler le projet :
    make

2. Lancer le programme :
    ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep​ [number_of_times_each_philosopher_must_eat]​

    ./philo 5 800 200 200 3

## Ressources 🇫🇷
https://www.codequoi.com/threads-mutex-et-programmation-concurrente-en-c/

--------------------------------------------------------------------------------------------------------------------

/*This project was created as part of the 42 program by rhorace.*/ 🇬🇧

# philo 🇬🇧

## Description 🇬🇧
This is an implementation of the Dining Philosophers Problem, a classic problem in computer science.

Situation
    ● N philosophers are seated around a table
    ● There are N forks (one between each philosopher)
    ● To eat, a philosopher must take two forks
    ● The philosophers alternate between:
        ○ eating
        ○ sleeping
        ○ thinking
    ● If they do not eat within a certain time, they die

The objective: to avoid deadlocks, race conditions, and ensure a correct simulation.

## Constraints 🇬🇧
1. One thread per philosopher
    In main.c (lines 24 to 30)

        pthread_create(&rules.philos[i].th, NULL, philo_routine, &rules.philos[i]);

2. Only one fork per philosopher
    In init.c/init_forks() (lines 28 and 29)
    Each fork is a unique mutex in an array forks_mtx[n]

        rules->forks_mtx = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) * rules->n);

    In init_philo(), line 58

        rules->philos[i].left_fork_mtx = &rules->forks_mtx[i];

3. One mutex per fork
    In routine.c (lines 15 to 34 and lines 36 to 40)
    In lock_two_forks() and unlock_two_forks()

    The mutex represents the state of the fork
        ○ Available fork = unlocked mutex
        ○ Taken fork = mutex locked by a Philosopher

4. Death Management
    Death is managed by a thread whose routine is monitor_routine(), which loops and checks if a Philosopher has died.
        if (now_ms() - get_last_meal(&philo[i]) > rules->die)
    If a Philosopher dies, the monitor sets stop to 1.
        set_stop(rules, 1);
    If stop is 1, the loop that feeds the Philosophers stops.
        while (!get_stop(philo->rules))

## Instructions 🇬🇧
1. Compile the project:
    make

2. Run the program:
    ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep​ [number_of_times_each_philosopher_must_eat]​

    ./philo 5 800 200 200 3

## Resources 🇬🇧
https://www.codequoi.com/threads-mutex-et-programmation-concurrente-en-c/
