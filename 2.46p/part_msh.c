/* Based on part_msg.msg, converted manually. */

#define VERSION "2.46   github.com/binary-manu/rpm"

#ifdef LANG_en  /* Configurable from the command line: -DLANG_en */
#  define TEXT_en(t) t
#else
#ifdef LANG_se
#  define TEXT_se(t) t
#else
#ifdef LANG_sp
#  define TEXT_sp(t) t
#else
#ifdef LANG_de
#  define TEXT_de(t) t
#else
#ifdef LANG_ru
#  define TEXT_ru(t) t
#else
#ifdef LANG_fr
#  define TEXT_fr(t) t
#else
#ifdef LANG_it
#  define TEXT_it(t) t
#else
#ifdef LANG_nl
#  define TEXT_nl(t) t
#else
#ifdef LANG_cs
#  define TEXT_cs(t) t
#else
#  define TEXT_en(t) t  /* Default language is en. */
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif

#ifndef TEXT_en
#  define TEXT_en(t)
#endif
#ifndef TEXT_se
#  define TEXT_se(t)
#endif
#ifndef TEXT_sp
#  define TEXT_sp(t)
#endif
#ifndef TEXT_de
#  define TEXT_de(t)
#endif
#ifndef TEXT_ru
#  define TEXT_ru(t)
#endif
#ifndef TEXT_fr
#  define TEXT_fr(t)
#endif
#ifndef TEXT_it
#  define TEXT_it(t)
#endif
#ifndef TEXT_nl
#  define TEXT_nl(t)
#endif
#ifndef TEXT_cs
#  define TEXT_cs(t)
#endif

char PROGRAM_TITLE[] =
    TEXT_en("Ranish Partition Manager       Version ")
    TEXT_se("Ranish Partion program         Version ")
    TEXT_sp("Ranish Director de Partici¢n   Versi¢n ")
    TEXT_de("Ranish Partition Manager       Version ")
    TEXT_ru("Ranish Partition Manager        Ç•‡·®Ô ")
    TEXT_fr("Ranish Partition Manager       Version ")
    TEXT_it("Ranish Partition Manager      Versione ")
    TEXT_nl("Ranish Partition Manager        Versie ")
    TEXT_cs("Ranish Partition Manager         Verze ")
    VERSION;
char MESG_GETTING[] =
    TEXT_en("Getting hard disk parameters ...")
    TEXT_se("LÑser hÜrd disk parametrar ...")
    TEXT_sp("Adquiriedo Disco Duro par†metros ...")
    TEXT_de("Ermittle Plattenparameter ...")
    TEXT_ru("á†Ø‡†Ë®¢†Ó Ø†‡†¨•‚‡Î §®·™† ...")
    TEXT_fr("Recherche des paramätres ...")
    TEXT_it("Acquisizione parametri disco ...")
    TEXT_nl("Ophalen van vaste schijf parameters ...")
    TEXT_cs("Z°sk†v†n° parametrÖ disku ...")
    ;
char MESG_READING[] = "Reading partition table ...";
char ERROR_DISK_INFO[] =
    TEXT_en("Error getting hard disk parameters.")
    TEXT_se("Fel vid lÑsning av hÜrd disk parametrar.")
    TEXT_sp("Error consiguiendo par†metros del disco duro.")
    TEXT_de("Fehler beim Zugiff auf Festplatte.")
    TEXT_ru("éË®°™† Ø‡® Á‚•≠®® Ø†‡†¨•‚‡Æ¢ §®·™†.")
    TEXT_fr("Impossible d'obtenir les paramätres du disque dur.")
    TEXT_it("Errore nel ricavare i parametri del disco.")
    TEXT_nl("Fout tijdens ophalen van vaste schijf parameters.")
    TEXT_cs("Chyba p˝i p˝°stupu na disk.")
    ;
char HEADER_DISK[] =
    TEXT_en("Hard Disk  .     ... Mbytes [  .... cylinders  x ... heads  x .. sectors ]")
    TEXT_se("HÜrd Disk  .     ... Mbytes [  .... cylinders  x ... heads  x .. sectors ]")
    TEXT_sp("Disco Duro .     ... Mbytes [  .... cilindros  x ... lados  x .. sectores]")
    TEXT_de("Festplatte .     ... Mbytes [  .... Zylinder   x ... Kîpfe  x .. Sektoren]")
    TEXT_ru("Ç®≠Á•·‚•‡  .     ... å°†©‚  [  ....  Ê®´®≠§‡†  x ... ·‚Æ‡Æ≠ x .. ·•™‚Æ‡† ]")
    TEXT_fr("Disque Dur .     ... Moctet [  .... Cylindres  x ... tàtes  x .. secteurs]")
    TEXT_it("Disco rig. .     ... Mbytes [  ....  cilindri  x ...  test  x .. settori ]")
    TEXT_nl("Vaste sch. .     ... Mbyte  [  .... cylinders  x ... koppen x .. sectoren]")
    TEXT_cs("PevnÏ disk .     ... MBytÖ  [  .... cylindrÖ   x ... hlav   x .. sektorÖ ]")
    ;
char HEADER_CHS[] =
    TEXT_en("                File                Starting         Ending      Partition\r\n" "# Type Row   System Type         Cyl Head Sect    Cyl Head Sect  Size [KB]")
    TEXT_se("                Fil                 Startar          Slutar      Partition\r\n" "# ???? ???   System Typ          Cyl Sida Sekt    Cyl Sida Sekt  Strlk [K]")
    TEXT_sp("               Archivo             Comenzando      Finalizando   Partici¢n\r\n" "# ???? ??? Tipo de Sistema       Cil Lado Secc    Cil Lado Secc  tama§o[K]")
    TEXT_de("               Datei-               Start             Ende      Partitions\r\n" "# ???? ???   system Typ          Zyl Kopf Sekt    Zyl Kopf Sekt  Grî·e[KB]")
    TEXT_ru("                í®Ø                 è•‡¢Î©          èÆ·´•§≠®©       é°ÍÒ¨ \r\n" "# ???? ??? î†©´Æ¢Æ© ë®·‚•¨Î      ñ®´ ë‚Æ‡ ë•™‚    ñ®´ ë‚Æ‡ ë•™‚    ‡†ß§•´†")
    TEXT_fr("           Type de systäme           DÇbut            Fin       Taille[Ko]\r\n" "# ???? ???   de fichier          Cyl Face Sect    Cyl Face Sect  partition")
    TEXT_it("                File                Inizio            Fine      Partizione\r\n" "# ???? ??? Tipo di Sistema       Cil Lato Sett    Cil Lato Sett  Dim.  [K]")
    TEXT_nl("            Type bestands-           Begin            Eind        Partitie\r\n" "# ???? ???    systeem            Cyl Kop  Sect    Cyl Kop  Sect  Omvang[K]")
    TEXT_cs("         Typ souborovÇho           Poü†teün°        KoncovÏ      Velikost \r\n" "# ???? ???    systÇmu           cyl hlava sekt   cyl hlava sekt  obl. [KB]")
    ;
char HEADER_LBA[] =
    TEXT_en("                File             Starting  Number of     Ending  Partition\r\n" "# Type Row   System Type           sector    sectors     sector  Size [KB]")
    TEXT_se("                Fil               Startar      Antal     Slutar  Partition\r\n" "# ???? ???   System Typ            sektor   sektorer     sektor  Strlk [K]")
    TEXT_sp("               Archivo         Comenzando  N£mero de Finalizando Partici¢n\r\n" "# ???? ??? Tipo de Sistema         sector   sectores     sector  Tama§o[K]")
    TEXT_de("               Datei-             Start    Anzahl der    Ende   Partitions\r\n" "# ???? ???   system Typ            Sektor   Sektoren     Sektor  Grî·e[KB]")
    TEXT_ru("                í®Ø                è•‡¢Î© äÆ´®Á•·‚¢Æ  èÆ·´•§≠®©     é°ÍÒ¨ \r\n" "# ???? ??? î†©´Æ¢Æ© ë®·‚•¨Î        ·•™‚Æ‡   ·•™‚Æ‡Æ¢     ·•™‚Æ‡    ‡†ß§•´†")
    TEXT_fr("           Type de systäme        DÇbut    Nombre de     Fin    Taille[Ko]\r\n" "# ???? ???   de fichier           secteur   secteurs    secteur  partition")
    TEXT_it("                File              Inizio   Numero di     Fine   Partizione\r\n" "# ???? ??? Tipo di Sistema        settore   settori      settor  Dim.  [K]")
    TEXT_nl("            Type bestands-         Begin    Aantal       Eind     Partitie\r\n" "# ???? ???    systeem              sector   sectoren     sector  Omvang[K]")
    TEXT_cs("          Typ souborovÇho       Poü†teün°      Poüet    KoncovÏ   Velikost\r\n" "# ???? ???     systÇmu             sektor    sektorÖ     sektor  obl. [KB]")
    ;
char HEADER_EXT[] = "#  File System Type       Cyl Head Sect    Cyl Head Sect";
char HEADER_MINI[] = "# Partition   Size";
char USING_CHS[] = "Using CHS";
char USING_LBA[] = "Using LBA";
char PROBLEMS[] = "Problems";
char HELP[] = " Help ";
char HINT_MBR[] = "ENTER - Edit options    S - Save MBR to file   L - Load MBR from file";
char HINT_WIZ[] = "ENTER - Start wizard    INS - select file system   DEL - clear record" ;
char HINT_INS[] = "B - Boot flag on/off    INS - select file system   DEL - clear record";
char HINT_ROW[] = "1-4 - in which row in MBR to put this partition (space - don't care)";
char HINT_CHS[] = "Use: +,-,0-9,BkSp    Cyl=0..%,d   Head=0..%d   Sect=1..%d";
char HINT_LBA[] = "Use: +,-,0-9,BkSp    Starting=0..%,d   Sectors=1..%,d";
char ERR_PROBLEMS[] = " Problems with partition ";
char ERR_ZERO[] = "Partition size may not be zero";
char ERR_RANGE[] = "Partition addresses are out of range";
char ERR_OVERLAP[] = "Partition overlaps another partition";
char ERR_LOG_ORPH[] = "Partition is outside of extended partition";
char ERR_LOG_STRU[] = "Invalid layout of extended partition chain";
char ERR_CANT_READ[] = "Error reading boot sector from the disk";
char ERR_BOOT_SECT[] = "Boot sector doesn't have valid information";
char HEADER_SYSTYPE[] =
    TEXT_en("  ID     File System Type       Supported  ")
    TEXT_se("  ID     Fil System Typ            ???     ")
    TEXT_sp("  ID   Archivo Sistema Tipo        ???     ")
    TEXT_de("  ID     Dateisystem Typ           ???     ")
    TEXT_ru("  ID   í®Ø ‰†©´Æ¢Æ© ·®·‚•¨Î        ???     ")
    TEXT_fr("  ID   Type systäme fichier        ???     ")
    TEXT_it("  ID     Tipo di filesystem        ???     ")
    TEXT_nl("  ID   Bestandssysteem type        ???     ")
    TEXT_cs("  ID   Typ datovÇho systÇmu        ???     ")
    ;
char HINT_INSFSID[] = " INS - select unlisted file system ";
char PROMPT_FSID[] =
    TEXT_en("Enter two digit hex number: ")
    TEXT_se("Skriv fil system id: ")
    TEXT_sp("Entrar el id del archivo del systema: ")
    TEXT_de("Dateisystem ID: ")
    TEXT_ru("Ç¢•§®‚• Ë•·≠†§Ê†‚®‡®Á≠Î© ™Æ§ ·®·‚•¨Î: ")
    TEXT_fr("Entrez l'id du systäme de fichiers: ")
    TEXT_it("Inserire ID del file system: ")
    TEXT_nl("Bestandssysteem identificatie: ")
    TEXT_cs("Zadejte ü°slo souborovÇho systÇmu: ")
    ;
char MESG_UNSUPPORTED[] = "This is unsupported file system.\n" "No additional details are available.";
char MESG_WIZARD[] = "Press ENTER to start Partitioning Wizard,\n" "which will guide you through the creation\n" "of new partitions.";
char ERROR_MALLOC[] =
    TEXT_en("Cannot allocate more memory.")
    TEXT_se("Kunde inte allokera minne med malloc.")
    TEXT_sp("No pudo asignar mas memoria.")
    TEXT_de("Nicht genÅgend Speicher.")
    TEXT_ru("ç•§Æ·‚†‚ÆÁ≠Æ Ø†¨Ô‚®.")
    TEXT_fr("Impossible d'allouer plus de mÇmoire.")
    TEXT_it("Impossibile assegnare piu' memoria.")
    TEXT_nl("Er is onvoldoende geheugen beschikbaar.")
    TEXT_cs("M†lo pamÿti.")
    ;
char ERROR_READ_PART_TABLE[] =
    TEXT_en("Error reading MBR or EMBR from disk.")
    TEXT_se("Fel vid lÑsning av MBR ?? ???? frÜn disk.")
    TEXT_sp("Error leyendo MBR ?? ???? del disco.")
    TEXT_de("Fehler beim Lesen des MBR ?? ????.")
    TEXT_ru("éË®°™† Ø‡® Á‚•≠®® MBR ?? ???? · §®·™†.")
    TEXT_fr("Erreur de lecture du MBR ?? ???? du disque.")
    TEXT_it("Errore nella lettura del MBR ?? ???? dal disco.")
    TEXT_nl("Fout tijdens het lezen van de MBR ?? ????.")
    TEXT_cs("Chyba p˝i üten° MBR ?? ????.")
    ;
char ERROR_SAVE_PART_TABLE[] =
    TEXT_en("Error writing MBR or EMBR to disk.")
    TEXT_se("Fel vid skrivning av MBR ?? ???? till disk.")
    TEXT_sp("Error escribiendo MBR ?? ???? al disco.")
    TEXT_de("Fehler beim Schreiben ?? ???? des MBR.")
    TEXT_ru("éË®°™† ß†Ø®·® MBR ??? ???? ≠† §®·™.")
    TEXT_fr("Erreur d'Çcriture du MBR ?? ???? du disque.")
    TEXT_it("Errore nella scrittura del MBR ?? ???? sul disco.")
    TEXT_nl("Fout tijdens het schrijven van de MBR ?? ????.")
    TEXT_cs("Chyba p˝i z†pisu MBR ?? ????.")
    ;
char ERROR_READ_FILE[] =
    TEXT_en("Error reading from file.")
    TEXT_se("Fel vid lÑsning frÜn fil.")
    TEXT_sp("Error leyendo desde archivo.")
    TEXT_de("Fehler beim Lesen der Datei.")
    TEXT_ru("éË®°™† Ø‡® Á‚•≠®® ®ß ‰†©´†.")
    TEXT_fr("Erreur de lecture d'un fichier.")
    TEXT_it("Errore nella lettura da file.")
    TEXT_nl("Fout bij het lezen van het bestand.")
    TEXT_cs("Chyba p˝i üten° souboru.")
    ;
char ERROR_SAVE_FILE[] =
    TEXT_en("Error writing to file.")
    TEXT_se("Fel vid skrivning till fil.")
    TEXT_sp("Error escribiendo al archivo.")
    TEXT_de("Fehler beim Schreiben in Datei.")
    TEXT_ru("éË®°™† Ø‡® ß†Ø®·® ¢ ‰†©´.")
    TEXT_fr("Erreur d'Çcriture d'un fichier.")
    TEXT_it("Errore nella scrittura su file.")
    TEXT_nl("Fout bij het schrijven naar het bestand.")
    TEXT_cs("Chyba p˝i z†pisu souboru.")
    ;
char MESG_PART_TABLE_SAVED[] =
    TEXT_en("Partition table was saved to hard disk.")
    TEXT_se("?????? Ñr sparad till hÜrd disk.")
    TEXT_sp("?????? fue guardado en el disco duro.")
    TEXT_de("?????? wurde geschrieben.")
    TEXT_ru("?????? ·ÆÂ‡†≠Ò≠ ≠† §®·™.")
    TEXT_fr("?????? sauvÇ sur le disque dur.")
    TEXT_it("?????? ä stato salvato sul disco.")
    TEXT_nl("?????? is opgeslagen.")
    TEXT_cs("?????? byl zaps†n na disk.")
    ;
char MESG_COPYING[] = "^Copying...                                          Press ESC to cancel";
char MESG_CLEANING[] =
    TEXT_en("^Cleaning...                                         Press ESC to cancel")
    TEXT_se("^Rensar...                                     Tryck ESC fîr att avbryta")
    TEXT_sp("^Borrando...                                  Presione ESC para cancelar")
    TEXT_de("^RÑume auf...                                          Abbrechen mit ESC")
    TEXT_ru("^ó®·‚®¨...                                        ç†¶¨®‚• ESC §´Ô Æ‚¨•≠Î")
    TEXT_fr("^Nettoyage...                                 Pressez Echap pour annuler")
    TEXT_it("^Cancellazione...                              Premere ESC per annullare")
    TEXT_nl("^Bezig met schoonmaken...                    Druk op ESC om af te breken")
    TEXT_cs("^VÏmaz...                                       Odvolat stisknut°m <ESC>")
    ;
char MESG_VERIFYING[] =
    TEXT_en("^Verifying...                                        Press ESC to cancel")
    TEXT_se("^Verifierar...                                 Tryck ESC fîr att avbryta")
    TEXT_sp("^Verificando...                               Presione ESC para cancelar")
    TEXT_de("^Verifiziere...                                        Abbrechen mit ESC")
    TEXT_ru("^Ç•‡®‰®Ê®‡„Ó...                                   ç†¶¨®‚• ESC §´Ô Æ‚¨•≠Î")
    TEXT_fr("^VÇrification...                              Pressez Echap pour annuler")
    TEXT_it("^Verifica...                                   Premere ESC per annullare")
    TEXT_nl("^Bezig met controleren...                    Druk op ESC om af te breken")
    TEXT_cs("^Kontrola...                                    Odvolat stisknut°m <ESC>")
    ;
char MESG_FORMATTING[] =
    TEXT_en("^Formatting...                                       Press ESC to cancel")
    TEXT_se("^Formatterar...                                Tryck ESC fîr att avbryta")
    TEXT_sp("^Formatiando...                               Presione ESC para cancelar")
    TEXT_de("^Formatiere...                                         Abbrechen mit ESC")
    TEXT_ru("^îÆ‡¨†‚®‡„Ó...                                    ç†¶¨®‚• ESC §´Ô Æ‚¨•≠Î")
    TEXT_fr("^Formatage...                                 Pressez Echap pour annuler")
    TEXT_it("^Formattazione...                              Premere ESC per annullare")
    TEXT_nl("^Bezig met formatteren...                    Druk op ESC om af te breken")
    TEXT_cs("^Form†tov†n°...                                 Odvolat stisknut°m <ESC>")
    ;
char MESG_FORMAT_OK[] =
    TEXT_en("Format completed.")
    TEXT_se("Formattering slutfîrd.")
    TEXT_sp("Formato completo.")
    TEXT_de("Formatieren beendet.")
    TEXT_ru("îÆ‡¨†‚ ß†¢•‡Ë•≠.")
    TEXT_fr("Formatage terminÇ.")
    TEXT_it("Formattazione completata.")
    TEXT_nl("formatteren gereed.")
    TEXT_cs("Form†tov†n° dokonüeno.")
    ;
char WARN_FORMAT_CANCEL[] =
    TEXT_en("Format canceled by user.")
    TEXT_se("Formattering avbruten av anvÑndare.")
    TEXT_sp("Formato cancelado por usuario.")
    TEXT_de("Formatierung abgebrochen.")
    TEXT_ru("îÆ‡¨†‚ Æ‚¨•≠Ò≠ ØÆ´ÏßÆ¢†‚•´•¨.")
    TEXT_fr("Formatage interrompu par l'utilisateur.")
    TEXT_it("Formattazione annullata dall'utente.")
    TEXT_nl("Formatteren is afgebroken.")
    TEXT_cs("Form†tov†n° p˝eruÁeno ußivatelem.")
    ;
char ERROR_FORMAT_FAILED[] =
    TEXT_en("Format failed.")
    TEXT_se("Formattering misslyckades.")
    TEXT_sp("Formato fallo.")
    TEXT_de("Formatierung fehlgeschlagen.")
    TEXT_ru("îÆ‡¨†‚®‡Æ¢†≠®• ≠• ·Æ·‚ÆÔ´Æ·Ï.")
    TEXT_fr("Formatage ratÇ.")
    TEXT_it("Formattazione fallita.")
    TEXT_nl("Formatteren mislukt.")
    TEXT_cs("Form†tov†n° ukonüeno chybou.")
    ;
char MESG_VERIFY_OK[] =
    TEXT_en("Verification completed. No bad sectors found.")
    TEXT_se("Verifiering avslutad. Inga dÜliga sektorer funna.")
    TEXT_sp("Verificaci¢n completa. No encontro sectores malos.")
    TEXT_de("OberflÑchentest beendet. Keine Fehler gefunden.")
    TEXT_ru("Ç•‡®‰®™†Ê®Ô ß†¢•‡Ë•≠†. ë°Æ©≠ÎÂ ·•™‚Æ‡Æ¢ ≠•‚. ç® Æ§≠Æ£Æ.")
    TEXT_fr("VÇrification terminÇe. Aucun secteur dÇfectueux.")
    TEXT_it("Verifica completata. Nessun settore difettoso.")
    TEXT_nl("Controle voltooid. Geen slechte sectoren gevonden.")
    TEXT_cs("Test povrchu dokonüen, vadnÇ sektory nebyly nalezeny.")
    ;
char WARN_VERIFY_CANCEL[] =
    TEXT_en("Verification canceled by user.")
    TEXT_se("Verifiering avbruten av anvÑndare.")
    TEXT_sp("Verificaci¢n cancelada por usuario.")
    TEXT_de("OberflÑchentest abgebrochen.")
    TEXT_ru("Ç•‡®‰®™†Ê®Ô Æ‚¨•≠•≠† ØÆ´ÏßÆ¢†‚•´•¨.")
    TEXT_fr("VÇrification interompue par l'utilisateur.")
    TEXT_it("Verifica annullata dall'utente.")
    TEXT_nl("Controle afgebroken.")
    TEXT_cs("Test povrchu p˝eruÁen ußivatelem.")
    ;
char IPL_HINT_SPACE[] =
    "   Use Space to cycle\n"
    "   through the values\n\n"
    "Press Enter when done\n"
#if 1  /*#ifdef DISK_SIM*/  /* !! bugfix: Make it conditional. */
    "Press F10 to simulate"
#endif
    ;
char IPL_OPTION1[] = "MBR Executable code:";
char IPL_OPTIONS[] = "Boot interface type:\n" "Check for viruses:  \n" "Boot prompt timeout:\n" "Default boot choice:";

char MENU_ADV_OPT_TITLE[] =
    TEXT_en("Menu title:")
    TEXT_se("Meny titel:")
    TEXT_sp("Titulo:")
    TEXT_de("Menu Titel:")
    TEXT_ru("á†£Æ´Æ¢Æ™:")
    TEXT_fr("Titre du menu:")
    TEXT_it("Titolo:")
    TEXT_nl("Menu titel:")
    TEXT_cs("N†zev nab°dky:")
    ;
char MENU_ADV_OPT_TIMEOUT[] =
    TEXT_en("Boot menu timeout:")
    TEXT_se("Boot meny avbrott:")
    TEXT_sp("Finalizo boot menu:")
    TEXT_de("Boot Menu Timeout:")
    TEXT_ru("Ç‡•¨Ô Æ¶®§†≠®Ô:")
    TEXT_fr("Limite de temps:")
    TEXT_it("Scadenza boot menu:")
    TEXT_nl("Boot menu time-out:")
    TEXT_cs("Timeout zav. nab.:")
    ;
char MENU_ADV_OPT_VIRCHECK[] =
    TEXT_en("Check for viruses:")
    TEXT_se("Kolla fîr virus:")
    TEXT_sp("Buscar virus:")
    TEXT_de("Auf Viren prÅfen:")
    TEXT_ru("è‡Æ¢•‡™† ≠† ¢®‡„·Î:")
    TEXT_fr("Antivirus MBR:")
    TEXT_it("Controllo virus:")
    TEXT_nl("Viruscontrole:")
    TEXT_cs("Kontrolovat viry:")
    ;
char MENU_ADV_OPT_CLEARSCR[] =
    TEXT_en("Clear screen:")
    TEXT_se("Rensa skÑrmen:")
    TEXT_sp("Limpiar pantalla:")
    TEXT_de("Bildschirm lîschen:")
    TEXT_ru("ó®·‚®‚Ï Ì™‡†≠:")
    TEXT_fr("Effacer l'Çcran:")
    TEXT_it("Cancella schermo:")
    TEXT_nl("Maak scherm leeg:")
    TEXT_cs("Smazat obrazovku:")
    ;
char MENU_ADV_OPT_DEFAULT[] =
    TEXT_en("Default boot menu:")
    TEXT_se("Standard boot meny:")
    TEXT_sp("Inicial menu boot:")
    TEXT_de("Default Boot Menu:")
    TEXT_ru("ç†Á†´Ï≠Æ• ¨•≠Ó:")
    TEXT_fr("Menu par dÇfaut:")
    TEXT_it("Menu boot standard:")
    TEXT_nl("Standaard menu:")
    TEXT_cs("Impl. zav. nab°dka:")
    ;
char MENU_ADV_OPT_PASSWORD[] =
    TEXT_en("Menu password:")
    TEXT_se("Menu password:")
    TEXT_sp("Contrasena menu:")
    TEXT_de("Menu password:")
    TEXT_ru("è†‡Æ´Ï:")
    TEXT_fr("Mot de passe:")
    TEXT_it("Menu password:")
    TEXT_nl("Menu wachtwoord:")
    TEXT_cs("Heslo nab°dky:")
    ;
char FS_NAME_UNUSED[] =  /* No more than 10 characters */
    TEXT_en("Unused")
    TEXT_se("Unused")
    TEXT_sp("Sin uso")
    TEXT_de("Leer")
    TEXT_ru("ç• ®·Ø.")
    TEXT_fr("InutilisÇ")
    TEXT_it("Non usato")
    TEXT_nl("Ongebruikt")
    TEXT_cs("Nevyußito")
    ;
char FS_NAME_HIDDEN[] =  /* No more than 10 characters */
    TEXT_en("Hidden")
    TEXT_se("Gîmd")
    TEXT_sp("Escondido")
    TEXT_de("Versteckt")
    TEXT_ru("ëØ‡Ô‚†≠")
    TEXT_fr("CachÇ")
    TEXT_it("Nascosto")
    TEXT_nl("Verborgen")
    TEXT_cs("Skryto")
    ;
char FS_NAME_UNKNOWN[] =  /* No more than 10 characters */
    TEXT_en("Unknown")
    TEXT_se("OkÑnd")
    TEXT_sp("No conocido"  "\0" "No conocid")
    TEXT_de("Unbekannt")
    TEXT_ru("ç•®ß¢•·‚≠Î©"  "\0" "ç•®ß¢•·‚.")
    TEXT_fr("Inconnu")
    TEXT_it("Sconsciuto")
    TEXT_nl("Onbekend")
    TEXT_cs("Nezn†mo")
    ;
char EXT_NOT_BOOTABLE[] =
    TEXT_en("\r\nExtended partition is not bootable." "\r\nHit a key to reboot...")
    TEXT_se("\r\nUtîkade partitionrn Ñr inte bootbar." "\r\nTryck en tangent fîr att boota om...")
    TEXT_sp("\r\nPartici¢n extendida no es bootable." "\r\nPresionar una tecla para reiniciar...")
    TEXT_de("\r\nExtended Partition ist nicht startbar." "\r\nTaste um das System neu zu starten...")
    TEXT_ru("\r\nê†·Ë®‡•≠≠Î© ‡†ß§•´ ≠• ß†£‡„ßÆÁ≠Î©." "\r\nç†¶¨®‚• ´Ó°„Ó ™´†¢®Ë„ ...")
    TEXT_fr("\r\nPartition Etendue non bootable." "\r\nPressez une touche pour redÇmarrer...")
    TEXT_it("\r\nPartizione estesa non avviabile." "\r\nPremere un tasto per riavviare...")
    TEXT_nl("\r\nUitgebreide partitie niet startbaar." "\r\nDruk een toets om te herstarten.")
    TEXT_cs("\r\nZ rozÁ°˝enÇ oblasti nelze zavÇst systÇm." "\r\nPro restartov†n° stisknÿte kl†vesu...")
    ;
char MESG_NON_SYSTEM[] =
    TEXT_en("\r\nSystem is not installed." "\r\nHit a key to reboot...")
    TEXT_se("\r\nSystem Ñr inte installerat." "\r\nTryck en tangent fîr reboot...")
    TEXT_sp("\r\nSistema no esta instalado." "\r\nPresione una tecla para reiniciar...")
    TEXT_de("\r\nKein System installiert." "\r\nTaste um das System neu zu starten...")
    TEXT_ru("\r\në®·‚•¨≠Î• ‰†©´Î Æ‚·„‚·‚¢„Ó‚." "\r\nç†¶¨®‚• ´Ó°„Ó ™´†¢®Ë„ ...")
    TEXT_fr("\r\nPas de systäme installÇ." "\r\nPressez une touche pour redÇmarrer...")
    TEXT_it("\r\nSistema non installato." "\r\nPremere un tasto per riavviare...")
    TEXT_nl("\r\nSysteem niet geinstalleerd." "\r\nDruk een toets om te herstarten...")
    TEXT_cs("\r\nSystÇm nen° instalov†n." "\r\nPro restartov†n° stisknÿte kl†vesu...")
    ;

char MAIN_BORDER[] = "…Õª∫ ∫»Õº";  /* Don't "translate" these, unless your code page requires */
char VERT_BORDER[] = "∫ ∫∫ ∫∫ ∫";
char HORIZONTAL[] = " ƒ ";
char STEP_BORDER[] = "…Õ—∫ ≥»Õœ";
char BOX1_BORDER[] = "«ƒ∂∫ ∫»Õº";
char BOX2_BORDER[] = "¬ƒ∂≥ ∫œÕº";
char SINGLE_BORDER[] = "⁄ƒø≥ ≥¿ƒŸ";
char PART_TYPE_PRI[] = "Pri %c";
char PART_TYPE_EXT[] = "∆ Ext";
char PART_TYPE_LOG[] = "√ Log";

char GUI_HELP_TEXT[] =
    "HELP\n\n"
    "A - Make floppy disk that boots PART.EXE\n"
    "B - Toggle boot flag\n"
    "C - Copy partition\n"
    "D - Copy entire disk\n"
    "E - Erase partition\n"
    "F - Format FAT-16 / FAT-32 partition\n"
    "H - Hide/unhide partition\n"
    "V - Verify partition's surface\n"
    "L - Load/save MBR from/to file\n"
    "S - Alias for L\n"
    "M - Load/save CMOS setting from/to file\n\n"
    "Run \"part -help\" for command line options\n\n"
    "For more information: codeberg.org/binary-manu/rpm\n";
