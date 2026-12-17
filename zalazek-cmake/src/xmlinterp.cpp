#include <xercesc/util/PlatformUtils.hpp>
#include "xmlinterp.hh"
#include <iostream>
#include <cassert>
#include <sstream>
#include <cstdlib>
#include <iostream>
#include <cstring>


using namespace std;


/*!
 * Konstruktor klasy. Tutaj należy zainicjalizować wszystkie
 * dodatkowe pola.
 */
XMLInterp4Config::XMLInterp4Config(Configuration& rConfig)
    : _rConfig(rConfig)
{
}


/*!
 * Metoda wywoływana jest bezpośrednio przed rozpoczęciem
 * przetwarzana dokumentu XML.
 */
void XMLInterp4Config::startDocument()
{
  cout << "*** Rozpoczecie przetwarzania dokumentu XML." << endl;
}


/*!
 * Metoda wywoływana jest bezpośrednio po zakończeniu
 * przetwarzana dokumentu XML.
 */
void XMLInterp4Config::endDocument()
{
  cout << "=== Koniec przetwarzania dokumentu XML." << endl;
}





/*!
 * Analizuje atrybuty elementu XML \p "Lib" i odpowiednio je interpretuje.
 * \param[in] rAttrs - atrybuty elementu XML \p "Lib".
 */

void XMLInterp4Config::ProcessLibAttrs(const xercesc::Attributes& rAttrs)
{
    if (rAttrs.getLength() != 1) {
        std::cerr << "Zla ilosc atrybutow dla Lib" << std::endl;
        return;
    }

    char* sParamName =
        xercesc::XMLString::transcode(rAttrs.getQName(0));

    char* sLibName =
        xercesc::XMLString::transcode(rAttrs.getValue(static_cast<XMLSize_t>(0)));

    if (std::strcmp(sParamName, "Name") != 0) {
        std::cerr << "Zla nazwa atrybutu dla Lib" << std::endl;
    } else {
        std::cout << "Dodaje biblioteke do konfiguracji: "
                  << sLibName << std::endl;

        _rConfig.AddLibName(std::string(sLibName));
    }

    xercesc::XMLString::release(&sParamName);
    xercesc::XMLString::release(&sLibName);
}

/*!
 * Analizuje atrybuty. Sprawdza czy ich nazwy są poprawne. Jeśli tak,
 * to pobiera wartości atrybutów (w postaci napisów) i przekazuje ...
 * \param[in] rAttrs - atrybuty elementu XML \p "Cube".
 */
void XMLInterp4Config::ProcessObjectAttrs(const std::string& rElemName, const xercesc::Attributes& rAttrs) 
{

    std::shared_ptr<GeomObject> pObj = std::make_shared<GeomObject>();
    pObj->SetType(rElemName); // wymaga metody SetType w GeomObject

    bool hasName = false;

    for (XMLSize_t i = 0; i < rAttrs.getLength(); ++i) {
        char* sAttrName  = xercesc::XMLString::transcode(rAttrs.getQName(i));
        char* sAttrValue = xercesc::XMLString::transcode(rAttrs.getValue(i));

        std::string attrName(sAttrName);
        std::istringstream iStrm(sAttrValue);

        if (attrName == "Name") {
            pObj->SetName(sAttrValue);
            hasName = true;
        }
        else if (attrName == "Shift") {
            float x, y, z;
            if (iStrm >> x >> y >> z) pObj->SetShift_m(x, y, z);
            else std::cerr << "Blad odczytu Shift dla " << rElemName << std::endl;
        }
        else if (attrName == "Scale") {
            float x, y, z;
            if (iStrm >> x >> y >> z) pObj->SetScale_m(x, y, z);
            else std::cerr << "Blad odczytu Scale dla " << rElemName << std::endl;
        }
        else if (attrName == "Trans_m") {
            float x, y, z;
            if (iStrm >> x >> y >> z) pObj->SetPos_m(x, y, z);
            else std::cerr << "Blad odczytu Trans_m dla " << rElemName << std::endl;
        }
        else if (attrName == "RotXYZ_deg") {
            float rx, ry, rz;
            if (iStrm >> rx >> ry >> rz) pObj->SetOrient_m(rx, ry, rz);
            else std::cerr << "Blad odczytu RotXYZ_deg dla " << rElemName << std::endl;
        }
        else if (attrName == "RGB") {
            int r, g, b;
            if (iStrm >> r >> g >> b) pObj->SetColor(r, g, b);
            else std::cerr << "Blad odczytu RGB dla " << rElemName << std::endl;
        }

        xercesc::XMLString::release(&sAttrName);
        xercesc::XMLString::release(&sAttrValue);
    }

    if (!hasName) {
        std::cerr << "Blad: Obiekt typu " << rElemName << " nie ma atrybutu Name." << std::endl;
        return;
    }

    _rConfig.AddGeomObject(pObj);
    std::cout << "Dodano obiekt (" << rElemName << "): " << pObj->GetName() << std::endl;
}








/*!
 * Wykonuje operacje związane z wystąpieniem danego elementu XML.
 * W przypadku elementu \p "Action" będzie to utworzenie obiektu
 * reprezentującego odpowiednią działanie robota.
 * W przypadku elementu \p "Parameter" będzie to zapisanie parametrów
 * związanych z danym działaniem.
 * \param[in] rElemName - nazwa elementu XML.
 * \param[in] rAttrs - atrybuty napotkanego elementu XML.
 */
void XMLInterp4Config::WhenStartElement(const std::string& rElemName,
                                        const xercesc::Attributes& rAttrs)
{
    if (rElemName == "Lib") {
        ProcessLibAttrs(rAttrs);
        return;
    }

    if (rElemName == "Cuboid" || rElemName == "Hemisphere" ||
        rElemName == "Prism"  || rElemName == "Cube") {
        ProcessObjectAttrs(rElemName, rAttrs);
        return;
    }
}




/*!
 * Metoda jest wywoływana po napotkaniu nowego elementu XML, np.
 * gdy zostanie napotkany element:
   \verbatim
     <Action Name="Rotate">
   \endverbatim
 *  to poprzez parametr \e xscElemName jest dostęp do nazwy elementu
 *  tzn. \p Action, 
 *  \param[in] pURI - (Uniform Resource Identifier) jeżeli nie jest on wyspecyfikowany
 *                    poprzez użycie atrybutów \p xmlns (o ile jego użycie jest przewidziane w gramatyce,
 *                    w tym przykładzie nie jest to przewidziane), to będzie to napis pusty.
 *  \param[in] pLocalName -  umożliwia dostęp do nazwy elementu XML.
 *                 W podanym przykładzie nazwą elementu XML jest "Action".
 *  \param[in] pQName - pełna kwalifikowana nazwa. To ma znaczenie, gdy użyta jest przestrzeń nazwa.
 *                      Wówczas poprzez ten parametr można otrzymać nazwę elementu wraz z prefiksem
 *                      przestrzeni nazwa. Jeśli przestrzeń nazw nie jest użyta (taka jak w tym
 *                      przykładzie), to \p pQName i \p pLocalName dostaczają identyczne napisy.
 *  \param[in] rAttrs -  lista atrybutów danego symbolu XML.
 *                 W przykładzie pokazanym powyżej listę atrybutów
 *                 będą stanowiły napisy:
 */
/*
 * Te metode nalezy odpowiednio zdekomponowac!!!
 */
void XMLInterp4Config::startElement(  const   XMLCh* const            pURI,
                                      const   XMLCh* const            pLocalName,
                                      const   XMLCh* const            pQName,
				      const   xercesc::Attributes&    rAttrs
                                    )
{
  char* sElemName = xercesc::XMLString::transcode(pLocalName);
  cout << "+++ Poczatek elementu: "<< sElemName << endl;

  WhenStartElement(sElemName, rAttrs);

  xercesc::XMLString::release(&sElemName);
}




/*!
 * Metoda zostaje wywołana w momencie zakończenia danego elementu
 * XML, np. jeżeli w pliku jest wpis:
   \verbatim
     <Lib Name="Rotate">
     </Lib>
   \endverbatim
 * to metoda ta zostanie wywołana po napotkaniu znacznika:
 * \verbatim</Lib>\endverbatim
 * Jeżeli element XML ma formę skróconą, tzn.
   \verbatim
     <Parametr Name="Rotate"/>
   \endverbatim
 * to wówczas wywołana metoda wywołana zostanie w momencie
 * napotkania sekwencji "/>"
 *  \param[in] pURI - (Uniform Resource Identifier) jeżeli nie jest on wyspecyfikowany
 *                    poprzez użycie atrybutów \p xmlns (o ile jego użycie jest przewidziane w gramatyce,
 *                    w tym przykładzie nie jest to przewidziane), to będzie to napis pusty.
 *  \param[in] pLocalName -  umożliwia dostęp do nazwy elementu XML.
 *                 W podanym przykładzie nazwą elementu XML jest "Lib".
 *  \param[in] pQName - pełna kwalifikowana nazwa. To ma znaczenie, gdy użyta jest przestrzeń nazwa.
 *                      Wówczas poprzez ten parametr można otrzymać nazwę elementu wraz z prefiksem
 *                      przestrzeni nazwa. Jeśli przestrzeń nazw nie jest użyta (taka jak w tym
 *                      przykładzie), to \p pQName i \p pLocalName dostaczają identyczne napisy.
 *                      
 */
void XMLInterp4Config::endElement(  const   XMLCh* const    pURI,
                                    const   XMLCh* const    pLocalName,
                                    const   XMLCh* const    pQName
                                 )
{
   char* sURI =  xercesc::XMLString::transcode(pURI);
   char* sElemName = xercesc::XMLString::transcode(pLocalName);
   char* sQName =  xercesc::XMLString::transcode(pQName);
   cout << "   URI: " << sURI << endl;
   cout << " QName: " << sQName << endl;
   cout << "----- Koniec elementu: "<< sElemName << endl;

   xercesc::XMLString::release(&sElemName);
}




/*!
 * Metoda wywoływana jest, gdy napotkany zostanie błąd fatalny,
 * np.
  \verbatim
    <Action Name="Rotate">
    </Parametr>
  \endverbatim
 * \param[in] rException - zawiera informacje dotyczące błędu w dokumencie,
 *                         linii, kolumny itp.
 */
void XMLInterp4Config::fatalError(const xercesc::SAXParseException&  rException)
{
   char* sMessage = xercesc::XMLString::transcode(rException.getMessage());
   char* sSystemId = xercesc::XMLString::transcode(rException.getSystemId());

   cerr << "Blad fatalny! " << endl
        << "    Plik:  " << sSystemId << endl
        << "   Linia: " << rException.getLineNumber() << endl
        << " Kolumna: " << rException.getColumnNumber() << endl
        << " Informacja: " << sMessage 
        << endl;

   xercesc::XMLString::release(&sMessage);
   xercesc::XMLString::release(&sSystemId);
}

/*!
 * Metoda jest wywoływana, gdy napotkany zostanie błąd, który nie
 * jest traktowany jako fatalny. W ten sposób traktowane są błędy
 * występujące w opisie gramatyki dokumentu.
 * \param[in] rException - zawiera informacje dotyczące błędu. Informacje
 *                     te to opis błędu oraz numer linii, w której
 *                     wystąpił błąd.
 */
void XMLInterp4Config::error(const xercesc::SAXParseException&  rException)
{
  cerr << "Blad ..." << endl;
  fatalError(rException);
  /*
   * Tutaj należy wstawić odpowiedni kod. Tekst wyświetlany powyżej
   * jest tylko "atrapą".
   */
}


/*!
 * Metoda wywołana jest w przypadku błędów, które nie są fatalne
 * i mogą być traktowane jako ostrzeżenia.
 * \param[in] rException - zawiera informacje dotyczące błędu w dokumencie,
 *                         linii, kolumny itp.
 */
void XMLInterp4Config::warning(const xercesc::SAXParseException&  rException)  
{
  cerr << "Ostrzezenie ..." << endl;

  /*
   * Tutaj należy wstawić odpowiedni kod. Tekst wyświetlany powyżej
   * jest tylko "atrapą".
   */
}
