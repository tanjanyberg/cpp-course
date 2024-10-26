# TDDE18 Labs and Dabs

Kommandon:

**git clone <HTTPS-länk>**: klona ner ett repo (se nedan)

**git add**: Lägger till filer att hantera, t.ex. **git add labb3.cc**

**git commit -m "meddelande"**: "Comittar" ett meddelande, d.v.s. du är nöjd och redo att pusha upp till repot.
Ex. **git commit -m "added CHECK to time_test.cc under to_string()"**

**git push**: pusha upp allt du commitat till repot

## _Vad menar du med repo?_
Ett repo är som en mapp, fast denna mapp ligger i _molnet_. Anledningen till att ha det här och inte på en dator, utom bragging rights, är att du eventuellt råkar ha sönder en labb, tar bort en fil av misstag, spiller Jolt Cola&trade; över hela datorn eller annat. Då har du tack vare av ditt framåttänk en back-up i cloudet som du kan drämma ner på vilken maskin som helst. Så jävla fucking ultra-ballt.

## _Nörd. Så detta är inget som krävs i kursen, utan du ville bara flexa dina skills?_
Kalla mig inte nörd.

Nja, det har andra funktioner än att vara en reservplats för din data. Du och dina medprogrammerare kan arbeta på en och samma kodbas (var dock försiktig med att programmera samtidigt i samma fil, det ogillas lite av git). Det medför att vi kan jobba i samma kod och vara bekant med samma grejer inför redovisning. Vidare kan jag se vad du har jobbat med, och du vad jag har jobbat med. Detta betyder att du inte behöver copy-pastea kod i en Teams-chatt eller Facebook som någon N0llan ifall du vill dela en lösning med mig. Committa och pusha räcker.

## _Committa? Pusha? Vad dillar du om, din gullegris?_
Okej, rewind, du gör det bara konstigt.

För vårt ändamål behöver du inte exakt hur git fungerar. Några rimliga metaforer:
|Kommando | Betydelse  |
|--------|---------|
|git add _fil_| "Git, håll ögonen på den här filen. Jag vill versionshantera den."|
|git commit -m "meddelande" |"Git, du vet de koder du har ögonen på som har förändrats? Jag är nöjd med dem. Här är ett meddelande för att beskriva vad jag gjort."|
|git push|"Git, alla de koder jag är nöjd med: skicka dem till repot. "|
|_EXTRA:_ git status |"Git, vilka filer har du koll på? Vad har ändrats? Vad har tagits bort?" mm.|


