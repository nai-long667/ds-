/* 读入字典 */
void loadDictionary()
{
    FILE *fp = fopen("dictionary3000.txt", "r");
    char buf[MAXLEN];

    if (fp == NULL)
        return;

    while (fgets(buf, sizeof(buf), fp))
    {
        int len = strlen(buf);

        while (len > 0 &&
               (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
        {
            buf[--len] = '\0';
        }

        strcpy(dict[wordCount++], buf);
    }

    fclose(fp);
}