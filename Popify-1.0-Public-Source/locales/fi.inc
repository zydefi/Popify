// Finnish translations. English defaults live in the dialog resources and source.
namespace finnish {
struct Text { int id; PCWSTR value; };
template<size_t N> void apply(HWND window,const Text (&labels)[N]){
 for(auto& label:labels)SetDlgItemText(window,label.id,label.value);
}
constexpr Text mainDialog[]={
 {131,L"ASETUKSET"},
 {175,L"Etsi"},
 {150,L"Sijainti ja liike"},
 {151,L"Ulkoasu"},
 {152,L"Ilmoitukset"},
 {153,L"Pikanäppäimet"},
 {155,L"Sovellus"},
 {126,L"Oma RGB…"},
 {121,L"Palauta oletukset"},
 {IDCANCEL,L"Peruuta"},
 {IDOK,L"Tallenna"},
 {400,L"Näyttö"},
 {401,L"Sijainti"},
 {404,L"Vedä ilmoitus haluamaasi paikkaan. Muuta kokoa vetämällä kulmasta."},
 {409,L"Animaatio"},
 {410,L"Häivytys (ms)"},
 {120,L"Kokeile"},
 {412,L"Pitkät nimet"},
 {123,L"Kokeile pitkää nimeä"},
 {405,L"Teema"},
 {406,L"Väriliuku"},
 {430,L"Asettelu"},
 {431,L"Kulmat"},
 {408,L"Peittävyys"},
 {124,L"Kansi"},
 {106,L"Artisti"},
 {109,L"Aikapalkki"},
 {432,L"Omat teemat"},
 {178,L"Avaa…"},
 {177,L"Tallenna…"},
 {122,L"Muokkaa osia, kokoa ja reunusta"},
 {507,L"Näytä ponnahdusilmoitukset"},
 {402,L"Tapahtuma"},
 {403,L"Kesto (0,1–20 sekuntia)"},
 {501,L"Kappale vaihtuu"},
 {502,L"Toisto jatkuu"},
 {503,L"Tauko"},
 {504,L"Äänenvoimakkuus muuttuu"},
 {505,L"Spotify yhdistyy"},
 {506,L"Kappaletta jäljellä 10 s"},
 {116,L"Pidä ilmoitus aina näkyvissä"},
 {125,L"Piilota, kun kappaletta ei ole"},
 {108,L"Käynnistä Windowsin mukana"},
 {434,L"Kieli"},
 {181,L"Tumma asetusikkuna"},
 {182,L"Vie asetukset…"},
 {183,L"Tuo asetukset…"},
 {435,L"Yhteyden tila"},
 {414,L"Seuraava kappale"},
 {415,L"Toisto / tauko"},
 {416,L"Lisää ääntä"},
 {417,L"Vähennä ääntä"},
 {418,L"Edellinen kappale"},
 {419,L"Näytä kappale"},
 {420,L"Kopioi artisti ja nimi"},
 {421,L"Äänen askel (%)"},
 {423,L"Paina näppäintä tai yhdistelmää. Tyhjennä hiiren oikealla."}
};
constexpr Text editor[]={
 {260,L"Siirrä osaa vetämällä. Muuta kokoa vetämällä vihreästä kulmasta."},
 {242,L"Palauta osa"},
 {243,L"Palauta asettelu"},
 {201,L"Oma koko (px)"},
 {261,L"Leveys"},
 {262,L"Korkeus"},
 {263,L"Kansi"},
 {264,L"Reunatyyli"},
 {265,L"Paksuus (px)"},
 {256,L"Reunus"},
 {266,L"Muokkaa sävyä napsauttamalla väriä."},
 {206,L"Kokeile"},
 {207,L"Palauta oletukset"},
 {IDCANCEL,L"Peruuta"},
 {IDOK,L"Käytä"}
};
constexpr Text picker[]={
 {IDCANCEL,L"Peruuta"},
 {IDOK,L"Valitse"}
};
constexpr PCWSTR editorTitle=L"Popify | Ilmoituseditori";
constexpr PCWSTR legacyFolder=L"Teemat";
constexpr PCWSTR languageName=L"Suomi";
constexpr PCWSTR connected=L"Yhteys muodostettu";
constexpr PCWSTR checkNotificationDurations=L"Tarkista ilmoitusten kestot.";
constexpr PCWSTR checkTheFileAndFolderPermissions=L"Tarkista tiedosto ja kansion kirjoitusoikeudet.";
constexpr PCWSTR resetAllTabsToTheirDefaults=L"Palautetaanko kaikkien välilehtien oletukset?";
constexpr PCWSTR invalidDuration=L"Anna 0,1–20 sekuntia, esimerkiksi 1,25.";
constexpr PCWSTR chooseAFadeTimeBetween100And3000Ms=L"Valitse häivytyksen kestoksi 100–3000 ms.";
constexpr PCWSTR checkDurationAndVolumeStep=L"Tarkista kesto ja äänenvoimakkuuden askel.";
constexpr PCWSTR duplicateShortcut=L"Sama pikanäppäin on käytössä kahdessa toiminnossa.";
constexpr PCWSTR invalidShortcut=L"Windows ei voinut varata pikanäppäintä. Toinen sovellus voi käyttää sitä. Kokeile toista näppäintä.";
constexpr PCWSTR partialRegistration=L"Kaikkia pikanäppäimiä ei voitu ottaa käyttöön. Asetukset tallennetaan silti.";
constexpr PCWSTR unableToChangeLaunchAtSignIn=L"Automaattisen käynnistyksen muuttaminen epäonnistui.";
constexpr PCWSTR unableToSaveSettings=L"Asetusten tallennus epäonnistui.";
constexpr PCWSTR settings=L"Asetukset…";
constexpr PCWSTR showTrack=L"Näytä kappale";
constexpr PCWSTR quit=L"Lopeta";
constexpr PCWSTR folderNotWritable=L"Asetuksia ei voitu tallentaa. Pura Popify kirjoitettavaan kansioon.";
constexpr PCWSTR startupBlocked=L"Windows esti automaattikäynnistyksen tallentamisen. Tarkista käynnistysasetus ja tallenna asetukset uudelleen.";
constexpr PCWSTR search=L"Haku";
constexpr PCWSTR allDisplays=L"Kaikki näytöt";
constexpr PCWSTR display=L"Näyttö ";
constexpr PCWSTR primary=L" (päänäyttö)";
constexpr PCWSTR noMatchingSetting=L"Asetusta ei löytynyt.";
constexpr PCWSTR large=L"Suuri";
constexpr PCWSTR customSize=L"Oma koko";
constexpr PCWSTR bottomRight=L"Oikea alakulma";
constexpr PCWSTR bottomLeft=L"Vasen alakulma";
constexpr PCWSTR topRight=L"Oikea yläkulma";
constexpr PCWSTR topLeft=L"Vasen yläkulma";
constexpr PCWSTR customPosition=L"Oma paikka";
constexpr PCWSTR smallSize=L"Pieni";
constexpr PCWSTR medium=L"Keskikokoinen";
constexpr PCWSTR shrinkScroll=L"Pienennä ja vieritä";
constexpr PCWSTR shrinkOnly=L"Vain pienennys";
constexpr PCWSTR scrollOnly=L"Vain vieritys";
constexpr PCWSTR off=L"Pois";
constexpr PCWSTR invalidDimensions=L"Leveys 280–1200 px, korkeus 110–480 px, kansi 0–400 px, reunus 0–8 px.";
constexpr PCWSTR cover=L"Kansikuva";
constexpr PCWSTR playbackStatus=L"Toiston tila";
constexpr PCWSTR title=L"Kappale";
constexpr PCWSTR artist=L"Artisti";
constexpr PCWSTR volume=L"Äänenvoimakkuus";
constexpr PCWSTR progress=L"Etenemispalkki";
constexpr PCWSTR elapsed=L"Kulunut aika";
constexpr PCWSTR remaining=L"Jäljellä oleva aika";
constexpr PCWSTR themeColor=L"Teeman väri";
constexpr PCWSTR solid=L"Yhtenäinen";
constexpr PCWSTR dashed=L"Katkoviiva";
constexpr PCWSTR dotted=L"Pisteet";
constexpr PCWSTR none=L"Ei reunusta";
constexpr PCWSTR startColor=L"Taustan alku";
constexpr PCWSTR endColor=L"Taustan loppu";
constexpr PCWSTR accentColor=L"Korostus";
constexpr PCWSTR titleColor=L"Kappale";
constexpr PCWSTR artistTime=L"Artisti ja aika";
constexpr PCWSTR progressColor=L"Aikapalkki";
constexpr PCWSTR border=L"Reunus";
constexpr PCWSTR noSpotifyFound=L"Spotifyta ei löytynyt";
constexpr PCWSTR noSpotifyFoundHelp=L"Avaa Spotify tietokoneella";
constexpr PCWSTR noPlayback=L"Ei toistoa";
constexpr PCWSTR noPlaybackHelp=L"Käynnistä toisto Spotifyssa";
constexpr PCWSTR noSpotifyAudio=L"Ääni-istunto puuttuu";
constexpr PCWSTR noSpotifyAudioHelp=L"Toista ääntä tällä koneella";
constexpr PCWSTR commandFailed=L"Komento epäonnistui";
constexpr PCWSTR commandFailedHelp=L"Yritä uudelleen Spotifyssa";
constexpr PCWSTR noAudioOutput=L"Äänilaite puuttuu";
constexpr PCWSTR noAudioOutputHelp=L"Liitä kuulokkeet tai kaiuttimet";
constexpr PCWSTR audioDeviceLost=L"Äänilaite poistui";
constexpr PCWSTR audioDeviceLostHelp=L"Tarkista äänen ulostulo";
constexpr PCWSTR audioServiceOff=L"Äänipalvelu ei toimi";
constexpr PCWSTR audioServiceOffHelp=L"Käynnistä Windows Audio";
constexpr PCWSTR spotifyIsMuted=L"Spotify on mykistetty";
constexpr PCWSTR spotifyIsMutedHelp=L"Poista mykistys mikseristä";
constexpr PCWSTR mixerUnavailable=L"Mikseri ei vastaa";
constexpr PCWSTR mixerUnavailableHelp=L"Tarkista Windowsin ääniasetukset";
constexpr PCWSTR cannotSkipTrack=L"Ohitus ei onnistu";
constexpr PCWSTR cannotSkipTrackHelp=L"Seuraava ei ole käytössä";
constexpr PCWSTR cannotGoBack=L"Paluu ei onnistu";
constexpr PCWSTR cannotGoBackHelp=L"Edellinen ei ole käytössä";
constexpr PCWSTR playPauseFailed=L"Toisto ei vaihtunut";
constexpr PCWSTR playPauseFailedHelp=L"Kokeile toistoa Spotifyssa";
constexpr PCWSTR clipboardBusy=L"Leikepöytä varattu";
constexpr PCWSTR clipboardBusyHelp=L"Yritä kopiointia uudelleen";
constexpr PCWSTR copyFailed=L"Kopiointi epäonnistui";
constexpr PCWSTR copyFailedHelp=L"Kappaletietoja ei voitu kopioida";
constexpr PCWSTR mediaAccessDenied=L"Mediakäyttö estetty";
constexpr PCWSTR mediaAccessDeniedHelp=L"Tarkista Windowsin oikeudet";
constexpr PCWSTR mediaUnavailable=L"Mediayhteys poikki";
constexpr PCWSTR mediaUnavailableHelp=L"Yhdistetään Windowsiin…";
constexpr PCWSTR noTrackDetails=L"Kappaletiedot puuttuvat";
constexpr PCWSTR noTrackDetailsHelp=L"Spotify ei välittänyt nimeä";
constexpr PCWSTR findingSpotify=L"Etsitään Spotifyta…";
constexpr PCWSTR findingSpotifyHelp=L"Tarkistetaan toistoa";
constexpr PCWSTR playingLabel=L"NYT SOI";
constexpr PCWSTR pausedLabel=L"TAUOLLA";
constexpr PCWSTR classic=L"Klassinen";
constexpr PCWSTR minimal=L"Minimalisti";
constexpr PCWSTR pill=L"Kapseli";
constexpr PCWSTR compact=L"Kompakti";
constexpr PCWSTR album=L"Albumi";
constexpr PCWSTR island=L"Saareke";
constexpr PCWSTR vinyl=L"Vinyyli";
constexpr PCWSTR sidebar=L"Sivupalkki";
constexpr PCWSTR downRight=L"↘ Oikealle alas";
constexpr PCWSTR right=L"→ Oikealle";
constexpr PCWSTR left=L"← Vasemmalle";
constexpr PCWSTR down=L"↓ Alas";
constexpr PCWSTR up=L"↑ Ylös";
constexpr PCWSTR upRight=L"↗ Oikealle ylös";
constexpr PCWSTR downLeft=L"↙ Vasemmalle alas";
constexpr PCWSTR upLeft=L"↖ Vasemmalle ylös";
constexpr PCWSTR solidColor=L"Tasaväri";
constexpr PCWSTR noAnimation=L"Ei animaatiota";
constexpr PCWSTR fade=L"Häivytys";
constexpr PCWSTR fromBottom=L"Alhaalta";
constexpr PCWSTR fromTop=L"Ylhäältä";
constexpr PCWSTR fromLeft=L"Vasemmalta";
constexpr PCWSTR fromRight=L"Oikealta";
constexpr PCWSTR bounce=L"Ponnahdus";
constexpr PCWSTR arc=L"Kaari";
constexpr PCWSTR swing=L"Keinahdus";
constexpr PCWSTR playing=L"Soi";
constexpr PCWSTR paused=L"Tauolla";
constexpr PCWSTR volumeMixer=L"Äänenvoimakkuus";
constexpr PCWSTR hotkeys=L"Pikanäppäimet";
constexpr PCWSTR active=L"Käytössä";
constexpr PCWSTR shortcutAlreadyInUse=L"Näppäinyhdistelmä varattu";
constexpr PCWSTR registrationFailed=L"Rekisteröinti epäonnistui";
constexpr PCWSTR dragThePopupToPositionIt=L"Vedä ilmoitus haluamaasi paikkaan";
constexpr PCWSTR dragACornerToResizeIt=L"Muuta kokoa vetämällä kulmasta.";
constexpr PCWSTR position=L"Sijainti ja liike";
constexpr PCWSTR appearance=L"Ulkoasu";
constexpr PCWSTR notifications=L"Ilmoitukset";
constexpr PCWSTR shortcuts=L"Pikanäppäimet";
constexpr PCWSTR savedThemes=L"Omat teemat";
constexpr PCWSTR application=L"Sovellus";
constexpr PCWSTR mayAffectPerformance=L"Saattaa vaikuttaa suorituskykyyn. ";
constexpr PCWSTR displayHint=L"Usealla näytöllä ilmoitus piirretään jokaiselle erikseen.";
constexpr PCWSTR animationHint=L"Liike vaatii useita päivityksiä animaation aikana.";
constexpr PCWSTR scrollingHint=L"Pitkän nimen vieritys piirtää ilmoitusta uudelleen.";
constexpr PCWSTR persistentHint=L"Näkyvää ilmoitusta päivitetään myös kappaleiden välillä.";
constexpr PCWSTR progressHint=L"Etenemispalkki päivittyy toiston aikana.";
constexpr PCWSTR noSavedThemes=L"Ei teemoja";
constexpr PCWSTR selectATheme=L"Valitse teema";
}
