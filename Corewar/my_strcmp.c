/*
** EPITECH PROJECT, 2025
** my_strcmp
** File description:
** task06
*/

int my_strcmp(char const *s1, char const *s2)
{
    int a = 0;

    while (s1[a] != '\0' && s2[a] != '\0'){
        if (s1[a] != s2[a]){
            return s1[a] - s2[a];
        }
        a = a + 1;
    }
    return s1[a] - s2[a];
}
