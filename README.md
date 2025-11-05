## philosophers

philosophers est un projet du cursus 42.
Le but est de simuler le **problème du dînet des philosophes**, en gérant les threads, la synchronisation et les verrous.

## Compilation

```bash
make
```

## Utilisation

```bash
./philosophers number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

## Contenu

* Gestion des philosophes avec **threads ou processus**
* Synchronisation avec mutexes et sémaphores
* Simulation des états : manger, dormir, penser et mourir
