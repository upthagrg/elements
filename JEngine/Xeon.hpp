#pragma once
/*
File: Xeon.hpp
Author: Glenn Upthagrove
Last Updated: 06/19/2024
Description: This header file contains the Xeon Web server and local harness of the Elements appication framework.
These are built off off the Oxygen networking library. And the Hydrogen archiecture library.
This can act as a web server for a website, local testing of the website, or as a local GUI for an Elements application.
This will allow for much more control over what the web server can do allowing a developer to extend past the basics of a web server and inject their own alterations to returned content.
This will be extended in several ways to include many many more capabilitites and improvements.
One of these future abilities will be a dynamicly genreated HTML engine (maybe it will be carbon, currently it is WebDoc.hpp) which will allow a web application that is not simply a delivery system of HTML or PHP.
*/

#include "Oxygen.hpp"

namespace Xeon {
#pragma region Xevents
    //The XEvents system allows the end programmer to make their own unique functions that are responsive to the web browser.
    //The XEvent is effectively a controlled function pointer to a function that takes in XEventParameters and return a string. 
    //The XEventParameters are a unified way to pass in paramters to all functions with one definition of input but any set of paramters the programmer needs.
    //The string returned is the HTTP and HTML the function returns to the web browser. It could be a full page or a smaller bit for doc element. 

    //XEventParameters manage the paramters for an XEvent. They are referenced by a string index and are themsleves always strings. 
    //Presence, and conversion to and from string are up to the end developer
    class XEventParameters {
    private:
        std::unordered_map<string, string> parms;
    public:
        XEventParameters();
        XEventParameters(const XEventParameters&);
        ~XEventParameters();
        void AddParameter(string);
        void SetParameterValue(string, string);
        bool TryGetParameter(string, string&);
        string& operator[](string index);
    };
    XEventParameters::XEventParameters() {}
    XEventParameters::~XEventParameters() {
        parms.clear();
    }
    XEventParameters::XEventParameters(const XEventParameters& copy) {
        parms = copy.parms;
    }
    void XEventParameters::AddParameter(string parm) {
        parms[parm] = "";
    }
    void XEventParameters::SetParameterValue(string parm, string value) {
        parms[parm] = value;
    }
    bool XEventParameters::TryGetParameter(string parm, string& value) {
        if (parms.contains(parm)) {
            value = parms[parm];
            return true;
        }
        else {
            return false;
        }
    }
    string& XEventParameters::operator[](string index) {
        return parms[index];
    }

    //XEvents hold addresses to functions that return string (HTTP & HTML) that take in XEventParamter objects
    using XEvent = string(*)(XEventParameters*);

    //XEventEngine allows to registering of XEvents (end developer written functions) to a list of available functions the Xeon will have access to
    class XEventEngine {
    private:
        std::unordered_map<string, XEvent> XEvents;
    public:
        XEventEngine();
        XEventEngine(const XEventEngine&);
        ~XEventEngine();
        XEvent& operator[](string index);
        bool RegisterXEvent(string, XEvent);
        bool EventExists(string);
    };
    XEventEngine::XEventEngine() {}
    XEventEngine::XEventEngine(const XEventEngine& copydata) {
        XEvents = copydata.XEvents;
    }
    XEventEngine::~XEventEngine() {
        XEvents.clear();
    }
    XEvent& XEventEngine::operator[](string index) {
        return XEvents[index];
    }
    bool XEventEngine::RegisterXEvent(string EventName, XEvent Function) {
        if (XEvents.contains(EventName)) { return false; }
        else if (Function == NULL) { return false; }
        else {
            XEvents[EventName] = Function;
            return true;
        }
    }
    bool XEventEngine::EventExists(string EventName) {
        if (XEvents.contains(EventName)) { return true; }
        else { return false; }
    }
#pragma endregion
#pragma region Enum
    enum DataTypes
    {
        HTML = 0,
        JPEG = 1,
        PNG = 2,
        ICO = 3,
        MP4 = 4,
        SVG = 5,
        CSS = 6,
        JAVASCRIPT = 7,
        JSON = 8,
        XML = 9,
        TXT = 10,
        PDF = 11,
        GIF = 12,
        WEBP = 13,
        BMP = 14,
        TIFF = 15,
        AVIF = 16,
        MP3 = 17,
        WAV = 18,
        OGG = 19,
        WEBM = 20,
        MOV = 21,
        M4A = 22,
        ZIP = 23,
        GZIP = 24,
        RAR = 25,
        SEVEN_ZIP = 26,
        WOFF = 27,
        WOFF2 = 28,
        TTF = 29,
        OTF = 30,
        CSV = 31,
        DOC = 32,
        DOCX = 33,
        XLS = 34,
        XLSX = 35,
        PPT = 36,
        PPTX = 37,
        WASM = 38,
        EOT = 39,
        RTF = 40
    };
#pragma endregion
#pragma region Base
    static const string SERVER_VERSION = "Xeon/0.0.1 (Win64)";
    class Xeon_Base;
    void Handle_Request(Xeon_Base*);
    class Xeon_Base {
    public:
        explicit Xeon_Base();
        explicit Xeon_Base(string, string, int, int, int, int);
        ~Xeon_Base();
        virtual void Start();
        virtual void Stop();
        virtual bool IsRunning() { return Running; }
        bool IsStarted() { return Run; }
        virtual O2::O2Data BuildResponse(string) { O2::O2Data a;  return a; }
        virtual char* Recieve(O2::O2SocketID);
        virtual void SendResponse(O2::O2SocketID, string);
        O2::O2SocketID* GetNextRequest();
        void CloseConnectedSocket(O2::O2SocketID);
        void Lock();
        void Unlock();
        void DebugMessage(string);
        void ToggleDebug();
        void SetPollTimeout(int);
        CONDITION_VARIABLE* GetCondition();
        CRITICAL_SECTION* GetLock();
        char* GetSocketMessage(O2::O2SocketID);
        void SetPatch(string);
        virtual string BuildIndex(string);
        virtual bool RegisterXEvent(string, XEvent);
        virtual string ProcessXEvent(string, XEventParameters);
        virtual void HandleXEvent(string, XEventParameters);

    protected:
        O2::O2Socket* Server_Socket;
        XEventEngine XEvents;
        O2::HTTPEngine* HTTPEngine;
        O2::O2Data* Response;
        bin* Content;
        bool Run;
        bool Running;
        bool OpenToLANAddress;
        bool OpenToLANPort;
        string LAN_Address;
        string Addr;
        int Port;
        int Allowed_Backlog;
        int Buffer_Size;
        bool XDebug;
        CRITICAL_SECTION ObjectLock;
        int WorkerThreads;
        vector<std::thread> Workers;
        int PollTimeout;
        string Path;
    };
    //Default constructor of Xeon_Base objects, this would be an unusable object in this state
    Xeon_Base::Xeon_Base() {
        InitializeCriticalSection(&ObjectLock);
        Run = false;
        Running = false;
        OpenToLANAddress = false;
        OpenToLANPort = false;
        Addr = "";
        Port = -1;
        Allowed_Backlog = -1;
        Buffer_Size = -1;
        XDebug = false;
        Server_Socket = new O2::O2Socket();
        WorkerThreads = 0;
        PollTimeout = 1;
        Path = ".\\";
    }
    //Constructor of a usable Xeon_Base object
    Xeon_Base::Xeon_Base(string lanaddress, string addr, int port, int allowed_backlog, int buffer_size, int workerthreads) {
        InitializeCriticalSection(&ObjectLock);
        Run = true;
        Running = false;
        LAN_Address = lanaddress;
        OpenToLANAddress = addr._Equal("0.0.0.0");
        OpenToLANPort = (port == 80 || port == 443);
        Addr = addr;
        Port = port;
        Allowed_Backlog = allowed_backlog;
        Buffer_Size = buffer_size;
        XDebug = false;
        Server_Socket = new O2::O2Socket(MAKEWORD(2, 2), AF_INET, SOCK_STREAM, IPPROTO_TCP, Buffer_Size, (workerthreads <= 0));
        WorkerThreads = workerthreads;
        PollTimeout = 30;
        Path = ".\\";
    }
    //Xeon_Base destructor
    Xeon_Base::~Xeon_Base() {
        if (Workers.size() > 0) {
            Workers.clear();
        }
        delete Server_Socket;
    }

    void Xeon_Base::SetPatch(string NewPath) {
        Path = NewPath;
    }

    string Xeon_Base::BuildIndex(string pPath) {
        string index = "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"UTF - 8\"><title>Index</title><style>body{font-family:'Segoe UI',Tahoma,sans-serif;margin:0;padding:0;background:#f5f8fa;color:#333;display:flex;align-items:center;justify-content:center;height:100vh;}.container{background:#fff;padding:40px;border-radius:12px;box-shadow:0 2px 8px rgba(0,0,0,0.1);max-width:500px;width:90%;}h1{text-align:center;color:#4a90e2;margin-bottom:25px;}ul{list-style:none;padding:0;margin:0;}li{margin:10px 0;}a{display:block;background:#f0f4f8;padding:12px 16px;border-radius:8px;text-decoration:none;color:#333;transition:background 0.2s,transform 0.1s;}a:hover{background:#4a90e2;color:#fff;transform:translateY(-2px);}</style></head><body><div class=\"container\"><h1>Index</h1><ul>";

        // This structure would distinguish a file from a
        // directory
        struct stat sb;

        // Looping until all the items of the directory are
        // exhausted
        bool failed = true;
        for (const auto& entry : std::filesystem::directory_iterator(pPath)) {

            // Converting the path to const char * in the
            // subsequent lines
            std::filesystem::path outfilename = entry.path();
            std::string outfilename_str = outfilename.string();
            const char* file_full_path = outfilename_str.c_str();

            string FullFile = file_full_path;
            string File = file_full_path;

            File = File.substr(pPath.length() +1, (File.length() - pPath.length() -1));
            if (!(stat(file_full_path, &sb) == 0 && !(sb.st_mode & S_IFDIR))) {
                //is a directory
                File.append("*");
            }
            index.append("<li><a href=\"" + File + "\">" + File + "</a></li>");
            failed = false;
        }

        index.append("</ul></div></body></html>");
        if (failed) {
            index = "";
        }
        string ret;
        ret = index;
        return ret;
    }

    //(virtual) Default start function, developers can override this
    void Xeon_Base::Start() {
        Lock();
        MyBase.Display("<--------------------------Xeon-------------------------->");
        MyBase.Display("");
        MyBase.Display("Binding Socket...");
        Server_Socket->PortBind(Addr, Port);

        MyBase.Display("Listening to Socket...");
        Server_Socket->PortListen(Allowed_Backlog);

        if (WorkerThreads > 0) {
            MyBase.Display("Starting Worker(s)...");
            for (int i = 0; i < WorkerThreads; i++) {
                Workers.push_back(std::thread(Handle_Request, this));
            }
        }

        string Message = "";
        Message.append("Started on ");
        Message.append(Addr);
        Message.append(":");
        Message.append(to_string(Port));
        MyBase.Display(Message);
        Message = "";
        if (LAN_Address != "" && OpenToLANAddress && OpenToLANPort) {
            Message.append("Any machine on local network can access at: ");
            Message.append(LAN_Address);
            MyBase.Display(Message);
            Message = "";
        }
        Message.append("Launch: http://localhost:");
        Message.append(to_string(Port));
        Message.append("/");
        MyBase.Display(Message);
        Message = "";

        //String to hold the incoming client request data 
        string IncomingMessage;
        //Set running flag
        Running = true;
        //Unlock the object for updates
        Unlock();
        //Begin loop listening for nrw connections
        O2::O2SocketID* NewConnection;
        while (Run) {
            if (WorkerThreads > 0) {
                //Add request to the queue
                Server_Socket->GetReadyRequests(PollTimeout, &Run);
                //TODO: if no maintenance thread, run maintenance
            }
            else {
                //No worker threads, must process on listener thread
                //Get New connections
                NewConnection = new O2::O2SocketID;
                *NewConnection = Server_Socket->AcceptNewConnection();

                if (*NewConnection > 0) {
                    IncomingMessage.append(Recieve(*NewConnection));
                    if (XDebug) {
                        MyBase.Display("<--------Request-------->\n\n");
                        MyBase.Display(IncomingMessage);
                        MyBase.Display("<--------End-------->\n\n");
                    }
                    SendResponse((*NewConnection), IncomingMessage);
                    IncomingMessage = "";
                }
            }
        }
        Running = false;
        MyBase.Display("Xeon Stopped.");
    }
    void Xeon_Base::CloseConnectedSocket(O2::O2SocketID ID) {
        //Close the connection
        Server_Socket->CloseConnectedSocket(ID);
    }
    //(virtual) Condensed response to a request with sanity check on specified connection. Developers can override this.
    void Xeon_Base::SendResponse(O2::O2SocketID ID, string Request) {
        if (!Request.empty()) {
            if (XDebug) {
                MyBase.Display("Xeon Read: ");
                MyBase.Display(Request);
            }
            O2::O2Data Response;
            //This server's O2Socket will send out the data from this server's respond function which is determined by the incoming request.
            try {
                Response = BuildResponse(Request);
            }
            catch(const std::runtime_error& e){
                Response = BuildResponse("GET /Resources/InternalServerError.html HTTP");
            }
            Server_Socket->Send(ID, Response);
        }
    }
    //(virtual) Stop the object. Developers can override this.
    void Xeon_Base::Stop() {
        Lock();
        MyBase.Display("Safely Stopping Xeon...");
        Run = false;
        MyBase.Display("Stopping Worker(s)...");
        for (int i = 0; i < Workers.size(); i++) {
            if (Workers[i].joinable()) {
                Workers[i].join();
            }
        }
        MyBase.Display("Worker(s) stopped");
        MyBase.Display("Closing Socket(s)...");
        Server_Socket->Close();
        Unlock();
    }
    O2::O2SocketID* Xeon_Base::GetNextRequest() {
        return Server_Socket->GetNextRequest();
    }
    //Retrieve string from the specified connetion
    char* Xeon_Base::Recieve(O2::O2SocketID ID) {
        return Server_Socket->Recieve(ID);
    }
    //Lock for object operations
    void Xeon_Base::Lock() {
        EnterCriticalSection(&ObjectLock);
    }
    //Unlock for object operations
    void Xeon_Base::Unlock() {
        LeaveCriticalSection(&ObjectLock);
    }
    //print the input if the object is in debug mode
    void Xeon_Base::DebugMessage(string Message) {
        if (XDebug){
            MyBase.Display(Message);
        }
    }
    //Turn on debug
    void Xeon_Base::ToggleDebug() {
        XDebug = !XDebug;
        Server_Socket->ToggleDebug();
    }
    void Xeon_Base::SetPollTimeout(int seconds) {
        PollTimeout = seconds;
    }
    CONDITION_VARIABLE* Xeon_Base::GetCondition() {
        return Server_Socket->GetCondition();
    }
    CRITICAL_SECTION* Xeon_Base::GetLock() {
        return Server_Socket->GetLock();
    }
    char* Xeon_Base::GetSocketMessage(O2::O2SocketID ID) {
        return Server_Socket->GetSocketMessage(ID);
    }

    bool Xeon_Base::RegisterXEvent(string EventName, XEvent Function) {
        return XEvents.RegisterXEvent(EventName, Function);
    }
    string Xeon_Base::ProcessXEvent(string event, XEventParameters parameters) {
        if (XEvents.EventExists(event)) {
            return XEvents[event](&parameters);
        }
        else {
            return "";
        }
    }
    void Xeon_Base::HandleXEvent(string event, XEventParameters parameters) {
        HTTPEngine->SetStatus(O2::HTTPStatus::OK);
        string X_EVENT_DATA = ProcessXEvent(event, parameters);
        if (X_EVENT_DATA == "") {
            X_EVENT_DATA = "<!DOCTYPE html><html><head><title>X EVENT TRIGGERED</title></head><body>";
            X_EVENT_DATA = X_EVENT_DATA + "<h1>X EVENT TRIGGERED</h1>";
            X_EVENT_DATA = X_EVENT_DATA + "<p>An X - Event has been triggered.</p></body> </html>";
        }
        HTTPEngine->SetContentLength(X_EVENT_DATA.length());
        Response->AddData(HTTPEngine->BuildHttpMessage(true));
        Content->SetData(X_EVENT_DATA.c_str(), X_EVENT_DATA.length()); //Convert data to binary
        Response->AddData(*Content);//Add the binary content to the reponse
        string XEventResponse = ProcessXEvent(event, parameters);
    }

    //non-member function for a worker thread to process member data
    void Handle_Request(Xeon_Base* b) {
        O2::O2SocketID* ID;
        string IncomingMessage;
        char* IncommingMessageCstr;
        DWORD timeout(100);
        while (b->IsStarted()) {
            ID = NULL;
            //limit queue poll to 100 times a second
            //Sleep(10);
            EnterCriticalSection(b->GetLock());
            while (ID == NULL) {
                ID = b->GetNextRequest();
                
                SleepConditionVariableCS(b->GetCondition(), b->GetLock(), timeout);
                if (!b->IsStarted()) {
                    MyBase.Display("Worker Stopping");
                    MyBase.Display("Worker cleaning up data");
                    MyBase.DeletePointer((void*)ID);
                    delete ID;
                    MyBase.Display("Worker data clean");
                    MyBase.Display("Worker releasing lock");
                    LeaveCriticalSection(b->GetLock());
                    MyBase.Display("Worker leaving function");
                    return;
                }
            }
            IncommingMessageCstr = NULL;
            IncommingMessageCstr = b->GetSocketMessage(*ID);
            if (IncommingMessageCstr != NULL) {
                IncomingMessage.append(IncommingMessageCstr);
                b->SendResponse((*ID), IncomingMessage);
                IncomingMessage = "";
            }
            //Dequeued ID, delete the data holding ID on the heap
            MyBase.DeletePointer((void*)ID);
            delete ID;
            LeaveCriticalSection(b->GetLock());
        }
    }
#pragma endregion

#pragma region Servers
    class Server_Base : public Xeon_Base {
    public:
        Server_Base();
        Server_Base(string, string, int, int, int, int);
        O2::O2Data BuildResponse(string);
    };
    Server_Base::Server_Base() : Xeon_Base() {}

    Server_Base::Server_Base(string lanaddress, string addr, int port, int allowed_backlog, int buffer_size, int workerthreads) : Xeon_Base(lanaddress, addr, port, allowed_backlog, buffer_size, workerthreads) {}

    O2::O2Data Server_Base::BuildResponse(string Request) {
        int FileLength = 0;
        int DataTypeEnm = HTML;
        string compare = "";
        string Line;
        bool IsXEvent = false;
        bool IsGETRequest = false;
        Response = new O2::O2Data();
        MyBase.AddPointer((void*)Response, "Xeon Server_Base::BuildResponse");
        Content = new bin();
        MyBase.AddPointer((void*)Content, "Xeon Server_Base::BuildResponse");
        bool ReturnIndexHtml = false;
        bool ReturnFolder = false;
        FILE* File;
        int FileSize = 0;
        string RequestedPath = "";

        std::regex File_Extension_Regex(
            R"(\.(?:html?|htm|jpg|jpeg|png|ico|mp4|svg|css|js|mjs|cjs|json|xml|txt|pdf|gif|webp|bmp|tif|tiff|avif|mp3|wav|ogg|oga|opus|webm|mov|m4a|zip|gz|rar|7z|woff|woff2|ttf|otf|csv|doc|docx|xls|xlsx|ppt|pptx|wasm|eot|rtf)$)",
            std::regex_constants::icase
        );
        std::regex File_Extension_html_Regex(R"(\.(?:html?|htm)$)", std::regex_constants::icase);
        std::regex File_Extension_jpg_Regex(R"(\.(?:jpg|jpeg)$)", std::regex_constants::icase);
        std::regex File_Extension_png_Regex(R"(\.png$)", std::regex_constants::icase);
        std::regex File_Extension_svg_Regex(R"(\.svg$)", std::regex_constants::icase);
        std::regex File_Extension_ico_Regex(R"(\.ico$)", std::regex_constants::icase);
        std::regex File_Extension_mp4_Regex(R"(\.mp4$)", std::regex_constants::icase);

        std::regex File_Extension_css_Regex(R"(\.css$)", std::regex_constants::icase);
        std::regex File_Extension_js_Regex(R"(\.(?:js|mjs|cjs)$)", std::regex_constants::icase);
        std::regex File_Extension_json_Regex(R"(\.json$)", std::regex_constants::icase);
        std::regex File_Extension_xml_Regex(R"(\.xml$)", std::regex_constants::icase);
        std::regex File_Extension_txt_Regex(R"(\.txt$)", std::regex_constants::icase);
        std::regex File_Extension_pdf_Regex(R"(\.pdf$)", std::regex_constants::icase);

        std::regex File_Extension_gif_Regex(R"(\.gif$)", std::regex_constants::icase);
        std::regex File_Extension_webp_Regex(R"(\.webp$)", std::regex_constants::icase);
        std::regex File_Extension_bmp_Regex(R"(\.bmp$)", std::regex_constants::icase);
        std::regex File_Extension_tiff_Regex(R"(\.(?:tif|tiff)$)", std::regex_constants::icase);
        std::regex File_Extension_avif_Regex(R"(\.avif$)", std::regex_constants::icase);

        std::regex File_Extension_mp3_Regex(R"(\.mp3$)", std::regex_constants::icase);
        std::regex File_Extension_wav_Regex(R"(\.wav$)", std::regex_constants::icase);
        std::regex File_Extension_ogg_Regex(R"(\.(?:ogg|oga|opus)$)", std::regex_constants::icase);
        std::regex File_Extension_webm_Regex(R"(\.webm$)", std::regex_constants::icase);
        std::regex File_Extension_mov_Regex(R"(\.mov$)", std::regex_constants::icase);
        std::regex File_Extension_m4a_Regex(R"(\.m4a$)", std::regex_constants::icase);

        std::regex File_Extension_zip_Regex(R"(\.zip$)", std::regex_constants::icase);
        std::regex File_Extension_gzip_Regex(R"(\.gz$)", std::regex_constants::icase);
        std::regex File_Extension_rar_Regex(R"(\.rar$)", std::regex_constants::icase);
        std::regex File_Extension_7z_Regex(R"(\.7z$)", std::regex_constants::icase);

        std::regex File_Extension_woff_Regex(R"(\.woff$)", std::regex_constants::icase);
        std::regex File_Extension_woff2_Regex(R"(\.woff2$)", std::regex_constants::icase);
        std::regex File_Extension_ttf_Regex(R"(\.ttf$)", std::regex_constants::icase);
        std::regex File_Extension_otf_Regex(R"(\.otf$)", std::regex_constants::icase);
        std::regex File_Extension_eot_Regex(R"(\.eot$)", std::regex_constants::icase);

        std::regex File_Extension_csv_Regex(R"(\.csv$)", std::regex_constants::icase);
        std::regex File_Extension_doc_Regex(R"(\.doc$)", std::regex_constants::icase);
        std::regex File_Extension_docx_Regex(R"(\.docx$)", std::regex_constants::icase);
        std::regex File_Extension_xls_Regex(R"(\.xls$)", std::regex_constants::icase);
        std::regex File_Extension_xlsx_Regex(R"(\.xlsx$)", std::regex_constants::icase);
        std::regex File_Extension_ppt_Regex(R"(\.ppt$)", std::regex_constants::icase);
        std::regex File_Extension_pptx_Regex(R"(\.pptx$)", std::regex_constants::icase);

        std::regex File_Extension_wasm_Regex(R"(\.wasm$)", std::regex_constants::icase);
        std::regex File_Extension_rtf_Regex(R"(\.rtf$)", std::regex_constants::icase);

        string X_Event_Prefix = "?event=XEvent";
        string X_Event_Event_Base_prefix = "EVENT";
        string X_Event_X_Event_Base_prefix = "XEVENT";
        string X_Event_X_Event_Value_prefix = "VALUE";
        string X_Event_requested = "";
        string X_Event_value = "";

        string Requested_File;
        vector<string> Filter;
        HTTPEngine = new O2::HTTPEngine();
        MyBase.AddPointer((void*)HTTPEngine, "Xeon Server_Base::BuildResponse");
        HTTPEngine->SetServerVersion(SERVER_VERSION);
        HTTPEngine->SetStatus(O2::HTTPStatus::OK);
        HTTPEngine->SetContentType(O2::HTTPContentType::HTML);
        vector<string> Tokens = TokenizeString(Request, "\n", Filter);
        //TODO: build a find for an ID for the session, if not found build one and redirect, maybe better for harness
        bool reset = true;
        bool is_base_path = true;
        if (Tokens.size() > 0) {
            Tokens = TokenizeString(Tokens[0], " /", Filter);
            for (int i = 0; i < Tokens.size(); i++) {
                compare = Tokens[i];
                if (to_upper(compare) == "GET") {
                    IsGETRequest = true;
                }
                if (compare.length() >= X_Event_Prefix.length() && compare.substr(0, X_Event_Prefix.length()) == X_Event_Prefix) {
                    IsXEvent = true;
                    vector<string> XEventTokens = TokenizeString(compare, "?-=&", Filter);
                    for (int x = 0; x < XEventTokens.size(); x++) {
                        if (to_upper(XEventTokens[x]) == X_Event_Event_Base_prefix) { continue; }
                        else if (to_upper(XEventTokens[x]) == X_Event_X_Event_Base_prefix) {
                            if (x < XEventTokens.size()-1) {
                                X_Event_requested = XEventTokens[x + 1];
                                if(x < XEventTokens.size() - 3 && (to_upper(XEventTokens[x + 2]) == X_Event_X_Event_Value_prefix)) {
                                    X_Event_value = XEventTokens[x + 3];
                                }
                                else {
                                    break;
                                }
                            }
                            else {
                                break;
                            }
                        }
                    }
                }
                if (!IsXEvent) {
                    if (to_upper(compare) != "GET" && to_upper(compare) != "HTTP" && !std::regex_search(compare, File_Extension_Regex)) {
                        if (Requested_File == "") {
                            Requested_File.append(Path);
                        }
                        Requested_File.append(Tokens[i]);
                        Requested_File.append("\\");
                        is_base_path = false;
                    }
                    if (std::regex_search(compare, File_Extension_Regex)) {
                        if (is_base_path) {
                            Requested_File.append(Path);
                        }
                        Requested_File.append(Tokens[i]);
                        reset = false;
                    }
                    if (to_upper(compare) != "HTTP") {
                        if (std::regex_search(compare, File_Extension_html_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::HTML);
                        }
                        else if (std::regex_search(compare, File_Extension_jpg_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::JPEG);
                        }
                        else if (std::regex_search(compare, File_Extension_png_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::PNG);
                        }
                        else if (std::regex_search(compare, File_Extension_svg_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::SVG);
                        }
                        else if (std::regex_search(compare, File_Extension_ico_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::ICO);
                        }
                        else if (std::regex_search(compare, File_Extension_mp4_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::MP4);
                        }
                        else if (std::regex_search(compare, File_Extension_css_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::CSS);
                        }
                        else if (std::regex_search(compare, File_Extension_js_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::JAVASCRIPT);
                        }
                        else if (std::regex_search(compare, File_Extension_json_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::JSON);
                        }
                        else if (std::regex_search(compare, File_Extension_xml_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::XML);
                        }
                        else if (std::regex_search(compare, File_Extension_txt_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::TXT);
                        }
                        else if (std::regex_search(compare, File_Extension_pdf_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::PDF);
                        }
                        else if (std::regex_search(compare, File_Extension_gif_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::GIF);
                        }
                        else if (std::regex_search(compare, File_Extension_webp_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::WEBP);
                        }
                        else if (std::regex_search(compare, File_Extension_bmp_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::BMP);
                        }
                        else if (std::regex_search(compare, File_Extension_tiff_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::TIFF);
                        }
                        else if (std::regex_search(compare, File_Extension_avif_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::AVIF);
                        }
                        else if (std::regex_search(compare, File_Extension_mp3_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::MP3);
                        }
                        else if (std::regex_search(compare, File_Extension_wav_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::WAV);
                        }
                        else if (std::regex_search(compare, File_Extension_ogg_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::OGG);
                        }
                        else if (std::regex_search(compare, File_Extension_webm_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::WEBM);
                        }
                        else if (std::regex_search(compare, File_Extension_mov_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::MOV);
                        }
                        else if (std::regex_search(compare, File_Extension_m4a_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::M4A);
                        }
                        else if (std::regex_search(compare, File_Extension_zip_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::ZIP);
                        }
                        else if (std::regex_search(compare, File_Extension_gzip_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::GZIP);
                        }
                        else if (std::regex_search(compare, File_Extension_rar_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::RAR);
                        }
                        else if (std::regex_search(compare, File_Extension_7z_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::SEVEN_ZIP);
                        }
                        else if (std::regex_search(compare, File_Extension_woff2_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::WOFF2);
                        }
                        else if (std::regex_search(compare, File_Extension_woff_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::WOFF);
                        }
                        else if (std::regex_search(compare, File_Extension_ttf_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::TTF);
                        }
                        else if (std::regex_search(compare, File_Extension_otf_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::OTF);
                        }
                        else if (std::regex_search(compare, File_Extension_eot_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::EOT);
                        }
                        else if (std::regex_search(compare, File_Extension_csv_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::CSV);
                        }
                        else if (std::regex_search(compare, File_Extension_docx_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::DOCX);
                        }
                        else if (std::regex_search(compare, File_Extension_doc_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::DOC);
                        }
                        else if (std::regex_search(compare, File_Extension_xlsx_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::XLSX);
                        }
                        else if (std::regex_search(compare, File_Extension_xls_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::XLS);
                        }
                        else if (std::regex_search(compare, File_Extension_pptx_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::PPTX);
                        }
                        else if (std::regex_search(compare, File_Extension_ppt_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::PPT);
                        }
                        else if (std::regex_search(compare, File_Extension_wasm_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::WASM);
                        }
                        else if (std::regex_search(compare, File_Extension_rtf_Regex)) {
                            HTTPEngine->SetContentType(O2::HTTPContentType::RTF);
                        }
                        else {
                            // Unknown file extension
                            HTTPEngine->SetContentType(O2::HTTPContentType::TXT);
                        }
                    }
                }
                if (to_upper(compare) == "HTTP") { break; }
            }
        }

        if (IsXEvent) {
            XEventParameters parms;
            parms.AddParameter("PARMNAME");
            parms["PARMNAME"] = "DATA";
            HandleXEvent(X_Event_requested, parms);
        }
        else {
            if (IsGETRequest) {
                if (reset) {
                    Requested_File = "";
                }
                if (Requested_File == "") {
                    for (int i = 1; i < Tokens.size(); i++) {
                        if (Tokens[i] != "HTTP") {
                            RequestedPath.append(Tokens[i]);
                        }
                        else {
                            ReturnFolder = true;
                            break;
                        }
                    }
                    //attempt to load index.html
                    Requested_File.append(Path);
                    if (RequestedPath == "") {
                        ReturnIndexHtml = true;
                        ReturnFolder = false;
                        Requested_File.append("index.html");
                    }

                    //if that does not exist, attempt to build an index

                }
                if (XDebug) {
                    string msg = "";
                    msg.append("File: ");
                    msg.append(Requested_File);
                    MyBase.Display(msg);
                }

                HTTPEngine->SetConnection(O2::HTTPConnection::CLOSED);

                //Get Content from file
                if (!ReturnFolder) {
                    File = fopen(Requested_File.c_str(), "rb");
                    if (!File && ReturnIndexHtml) {
                        ReturnFolder = true;
                    }
                    if (!ReturnFolder) {
                        if (!File) {
                            HTTPEngine->SetStatus(O2::HTTPStatus::OK);
                            Requested_File = "";
                            Requested_File.append(Path);
                            Requested_File.append("Resources\\ContentNotFound.html");
                            File = fopen(Requested_File.c_str(), "rb");
                        }
                        if (!File) {
                            HTTPEngine->SetStatus(O2::HTTPStatus::OK);
                            string NotFoundPage = "<!DOCTYPE html><html><head><title>That's a 404 from Xeon, Resource Not Found</title></head><body><h1>404 Not Found</h1><p>The page you are looking for could not be found.</p></body></html>";
                            HTTPEngine->SetContentLength(NotFoundPage.length());
                            Response->AddData(HTTPEngine->BuildHttpMessage(true));
                            Content->SetData(NotFoundPage.c_str(), NotFoundPage.length()); //Convert data to binary
                            Response->AddData(*Content);//Add the binary content to the reponse
                        }
                        else {
                            fseek(File, 0, SEEK_END);
                            FileSize = ftell(File);
                            fseek(File, 0, SEEK_SET);

                            HTTPEngine->SetContentLength(FileSize);

                            Response->AddData(HTTPEngine->BuildHttpMessage(true)); //Add the HTTP Headers to the response
                            char* FileData = new char[FileSize]; //TODO: this might be the memort leaks
                            memset(FileData, '\0', FileSize);

                            int BytesRead = 0;
                            do {
                                BytesRead = fread(FileData, 1, FileSize, File);
                            } while (BytesRead > 0);
                            fclose(File);

                            Content->SetData(FileData, FileSize); //Convert data to binary
                            delete[] FileData;
                            Response->AddData(*Content);//Add the binary content to the reponse
                        }
                    }
                }
                if (ReturnFolder) {
                    Requested_File = Path;
                    Requested_File.append(RequestedPath);
                    string index = BuildIndex(Requested_File);
                    if (index != "") {
                        HTTPEngine->SetContentLength(index.length());
                        Response->AddData(HTTPEngine->BuildHttpMessage(true));
                        Content->SetData(index.c_str(), index.length()); //Convert data to binary
                        Response->AddData(*Content);//Add the binary content to the reponse
                        HTTPEngine->SetStatus(O2::HTTPStatus::OK);
                    }
                    else {
                        HTTPEngine->SetStatus(O2::HTTPStatus::NOTFOUND);
                        Requested_File = "";
                        Requested_File.append(Path);
                        Requested_File.append("\Resources\ContentNotFound.html");
                        File = fopen(Requested_File.c_str(), "rb");
                        if (!File) {
                            string NotFoundPage = "<!DOCTYPE html><html><head><title>404 Not Found</title></head><body><h1>404 Not Found</h1><p>The page you are looking for could not be found.</p></body></html>";
                            HTTPEngine->SetContentLength(NotFoundPage.length());
                            Response->AddData(HTTPEngine->BuildHttpMessage(true));
                            Content->SetData(NotFoundPage.c_str(), NotFoundPage.length()); //Convert data to binary
                            Response->AddData(*Content);//Add the binary content to the reponse
                        }
                        else {
                            fseek(File, 0, SEEK_END);
                            FileSize = ftell(File);
                            fseek(File, 0, SEEK_SET);

                            HTTPEngine->SetContentLength(FileSize);

                            Response->AddData(HTTPEngine->BuildHttpMessage(true)); //Add the HTTP Headers to the response
                            char* FileData = new char[FileSize]; //TODO: this might be the memort leaks
                            memset(FileData, '\0', FileSize);

                            int BytesRead = 0;
                            do {
                                BytesRead = fread(FileData, 1, FileSize, File);
                            } while (BytesRead > 0);
                            fclose(File);

                            Content->SetData(FileData, FileSize); //Convert data to binary
                            delete[] FileData;
                            Response->AddData(*Content);//Add the binary content to the reponse
                        }
                    }
                }
            }
            else {
                ErrorAndDie(404, "Method not supported");
            }
        }
        O2::O2Data FinalResponse = *Response;
        MyBase.DeletePointer((void*)Response);
        MyBase.DeletePointer((void*)Content);
        MyBase.DeletePointer((void*)HTTPEngine);
        delete Response;
        delete Content;
        delete HTTPEngine;
        return FinalResponse;
    }

    class LocalServer : public Server_Base {
    public:
        LocalServer();
        LocalServer(int, int, int, bool);
    };

    LocalServer::LocalServer() : Server_Base("", "127.0.0.1", 8080, 20, MB(512), 0) {}

    LocalServer::LocalServer(int allowed_backlog, int buffer_size, int workerthreads, bool auto_start) : Server_Base("", "127.0.0.1", 8080, allowed_backlog, buffer_size, workerthreads) {
        if (auto_start) {
            this->Start();
        }
    }

    class WebServer : public Server_Base {
    public:
        WebServer();
        WebServer(int, int, int, bool);
    };

    WebServer::WebServer() : Server_Base(GetIP(), "0.0.0.0", 8080, 20, MB(512), 0) {}

    WebServer::WebServer(int allowed_backlog, int buffer_size, int workerthreads, bool auto_start) : Server_Base(GetIP(), "0.0.0.0", 80, allowed_backlog, buffer_size, workerthreads) {
        if (auto_start) {
            this->Start();
        }
    }

#pragma endregion

#pragma region Harnesses
    class Harness_Base : public Xeon_Base {
    private:
        string Page;
    public:
        Harness_Base();
        Harness_Base(string, string, string, int, int, int, int, bool);
        O2::O2Data BuildResponse(string);
    };
    Harness_Base::Harness_Base() : Xeon_Base() {
        Page = "";
    }

    Harness_Base::Harness_Base(string page, string lanaddress, string addr, int port, int allowed_backlog, int buffer_size, int workerthreads, bool debug) : Xeon_Base(lanaddress, addr, port, allowed_backlog, buffer_size, workerthreads) {
        Page = page;
    }

    O2::O2Data Harness_Base::BuildResponse(string Request) {
        O2::O2Data Response;
        //TODO: build this to use only XEvents
        string headers = "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: ";
        headers.append(to_string(Page.size()));
        headers.append("\n\n");
        Response.AddData(headers);

        bin Content;
        Content.SetData(Page.c_str(), Page.size());
        Response.AddData(Content);

        return Response;
    }

    class LocalHarness : public Harness_Base {
    public:
        LocalHarness();
        LocalHarness(string, int, int, int, bool, bool);
    };
    LocalHarness::LocalHarness() : Harness_Base("", "", "127.0.0.0", 8080, 20, KB(32), 0, false) {}

    LocalHarness::LocalHarness(string page, int allowed_backlog, int buffer_size, int workerthreads, bool auto_start, bool debug) : Harness_Base(page, "", "127.0.0.0", 8080, allowed_backlog, buffer_size, workerthreads, debug) {
        if (auto_start) {
            this->Start();
        }
    }

    class WebHarness : public Harness_Base {
    public:
        WebHarness();
        WebHarness(string, int, int, int, bool, bool);
    };
    WebHarness::WebHarness() : Harness_Base("", GetIP(), "0.0.0.0", 80, 20, KB(32), 0, false) {}

    WebHarness::WebHarness(string page, int allowed_backlog, int buffer_size, int workerthreads, bool auto_start, bool debug) : Harness_Base(page, GetIP(), "0.0.0.0", 80, allowed_backlog, buffer_size, workerthreads, debug) {
        if (auto_start) {
            this->Start();
        }
    }

#pragma region Examples and tests
    void runserver(Xeon::WebServer* server) {
        server->Start();
    }
    //this is an example of an XEvent that I will likely expand to real use
    string CharacterSheet(XEventParameters* parms) {
        string characterSheetHtml = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<title>D&D Character Sheet</title>

<style>
    body {
        font-family: Arial, sans-serif;
        background: #e8e5dc;
        color: #222;
        margin: 20px;
    }

    .character-sheet {
        max-width: 1100px;
        margin: auto;
        background: #fffdf5;
        border: 2px solid #333;
        padding: 20px;
        border-radius: 8px;
    }

    h1, h2 {
        margin: 0 0 10px;
        border-bottom: 2px solid #333;
        padding-bottom: 5px;
    }

    h2 {
        font-size: 18px;
        margin-top: 15px;
    }

    .top-grid {
        display: grid;
        grid-template-columns: repeat(4, 1fr);
        gap: 10px;
    }

    .field {
        border: 1px solid #777;
        padding: 8px;
        border-radius: 4px;
        min-height: 40px;
    }

    .field label {
        display: block;
        font-size: 11px;
        font-weight: bold;
        text-transform: uppercase;
        color: #555;
        margin-bottom: 5px;
    }

    .field input {
        width: 100%;
        border: none;
        background: transparent;
        font-size: 16px;
        font-weight: bold;
        outline: none;
        box-sizing: border-box;
    }

    .main-grid {
        display: grid;
        grid-template-columns: 1fr 2fr 1fr;
        gap: 15px;
        margin-top: 15px;
    }

    .ability {
        border: 1px solid #333;
        border-radius: 5px;
        padding: 8px;
        margin-bottom: 8px;
        text-align: center;
    }

    .ability input {
        width: 45px;
        font-size: 22px;
        font-weight: bold;
        text-align: center;
        border: none;
        background: transparent;
    }

    .ability label {
        display: block;
        font-size: 12px;
        font-weight: bold;
    }

    .stat-box {
        border: 1px solid #333;
        padding: 10px;
        text-align: center;
        border-radius: 5px;
        margin-bottom: 10px;
    }

    .stat-box label {
        display: block;
        font-size: 12px;
        font-weight: bold;
        margin-bottom: 5px;
    }

    .stat-box input {
        width: 100%;
        font-size: 24px;
        text-align: center;
        border: none;
        background: transparent;
        font-weight: bold;
    }

    textarea {
        width: 100%;
        min-height: 90px;
        resize: vertical;
        border: 1px solid #aaa;
        box-sizing: border-box;
        padding: 8px;
        font-family: inherit;
        background: #fffefa;
    }

    .skills-list {
        columns: 2;
        font-size: 13px;
    }

    .skills-list label {
        display: block;
        margin: 5px 0;
    }

    .bottom-grid {
        display: grid;
        grid-template-columns: 1fr 1fr;
        gap: 15px;
        margin-top: 15px;
    }

    @media (max-width: 750px) {
        .top-grid {
            grid-template-columns: repeat(2, 1fr);
        }

        .main-grid {
            grid-template-columns: 1fr;
        }

        .bottom-grid {
            grid-template-columns: 1fr;
        }
    }
</style>
</head>

<body>

<div class="character-sheet">

    <h1>D&D Character Sheet</h1>

    <div class="top-grid">
        <div class="field"><label>Character Name</label><input id="Charactername" value="Aragorn"></div>
        <div class="field"><label>Class & Level</label><input value="Ranger 5"></div>
        <div class="field"><label>Race</label><input value="Human"></div>
        <div class="field"><label>Background</label><input value="Outlander"></div>
        <div class="field"><label>Player Name</label><input value=""></div>
        <div class="field"><label>Alignment</label><input value="Neutral Good"></div>
        <div class="field"><label>Experience Points</label><input value="6500"></div>
        <div class="field"><label>Proficiency Bonus</label><input value="+3"></div>
    </div>

    <div class="main-grid">

        <div>
            <h2>Ability Scores</h2>

            <div class="ability"><label>STRENGTH</label><input value="16"><div>+3</div></div>
            <div class="ability"><label>DEXTERITY</label><input value="18"><div>+4</div></div>
            <div class="ability"><label>CONSTITUTION</label><input value="14"><div>+2</div></div>
            <div class="ability"><label>INTELLIGENCE</label><input value="12"><div>+1</div></div>
            <div class="ability"><label>WISDOM</label><input value="15"><div>+2</div></div>
            <div class="ability"><label>CHARISMA</label><input value="10"><div>+0</div></div>
        </div>

        <div>
            <h2>Combat</h2>

            <div class="top-grid">
                <div class="stat-box"><label>Armor Class</label><input value="16"></div>
                <div class="stat-box"><label>Initiative</label><input value="+4"></div>
                <div class="stat-box"><label>Speed</label><input value="30"></div>
                <div class="stat-box"><label>Hit Points</label><input value="44"></div>
            </div>

            <div class="top-grid">
                <div class="stat-box"><label>Hit Dice</label><input value="5d10"></div>
                <div class="stat-box"><label>Death Saves</label><input value="0 / 0"></div>
            </div>

            <h2>Skills</h2>
            <div class="skills-list">
                <label><input type="checkbox"> Acrobatics</label>
                <label><input type="checkbox"> Animal Handling</label>
                <label><input type="checkbox" checked> Arcana</label>
                <label><input type="checkbox"> Athletics</label>
                <label><input type="checkbox"> Deception</label>
                <label><input type="checkbox"> History</label>
                <label><input type="checkbox" checked> Insight</label>
                <label><input type="checkbox"> Intimidation</label>
                <label><input type="checkbox" checked> Investigation</label>
                <label><input type="checkbox"> Medicine</label>
                <label><input type="checkbox" checked> Nature</label>
                <label><input type="checkbox" checked> Perception</label>
                <label><input type="checkbox"> Performance</label>
                <label><input type="checkbox"> Persuasion</label>
                <label><input type="checkbox" checked> Religion</label>
                <label><input type="checkbox"> Sleight of Hand</label>
                <label><input type="checkbox" checked> Stealth</label>
                <label><input type="checkbox" checked> Survival</label>
            </div>

            <h2>Attacks & Weapons</h2>
            <textarea>Longsword: +7 to hit, 1d8+4 slashing
Longbow: +7 to hit, 1d8+4 piercing</textarea>
        </div>

        <div>
            <h2>Saving Throws</h2>
            <div class="skills-list" style="columns: 1;">
                <label><input type="checkbox"> Strength</label>
                <label><input type="checkbox" checked> Dexterity</label>
                <label><input type="checkbox"> Constitution</label>
                <label><input type="checkbox"> Intelligence</label>
                <label><input type="checkbox" checked> Wisdom</label>
                <label><input type="checkbox"> Charisma</label>
            </div>

            <h2>Equipment</h2>
            <textarea>Longsword
Longbow
Leather Armor
Explorer's Pack
Rope (50 ft)</textarea>

            <h2>Features & Traits</h2>
            <textarea>Favored Enemy
Natural Explorer
Extra Attack</textarea>

            <h2>Spellcasting</h2>
            <textarea>Spell Save DC: 13
Spell Attack Bonus: +5
Spell Slots: 4 / 2</textarea>
        </div>

    </div>

    <div class="bottom-grid">
        <div><h2>Personality Traits</h2><textarea></textarea></div>
        <div><h2>Ideals</h2><textarea></textarea></div>
        <div><h2>Bonds</h2><textarea></textarea></div>
        <div><h2>Flaws</h2><textarea></textarea></div>
    </div>

    <h2>Backstory & Notes</h2>
    <textarea style="min-height:150px;"></textarea>

</div>

</body>
</html>
)HTML";
        return characterSheetHtml;
    }

    void XeonSetupWizard() {
        string Input;
        int Backlog = 1;
        int Buffer = KB(32);
        int Threads = 0;
        int UseDefault = -1;
        bool Fail;
        char Next;
        int AdditionalLogging = -1;
        int PollTimeOut = 30;
        string NewPath = ".\\ServerFiles\\";
        MyBase.Display("Welcome to the Xeon Set Up Wizard");
        do {
            Fail = false;
            UseDefault = GetIntInput("Would you like to use the default configuration? (2 workers, no additional logging, 60 second timeout, .\\ServerFiles\\ base path) \n1 - Yes\n2 - No?", true, false, true);
            if (UseDefault > 2) {
                MyBase.Display("Please enter 1-Yes\nor\n2-No");
                Fail = true;
            }
        } while (Fail);
        if (UseDefault == 1) {
            Threads = 2;
            AdditionalLogging = 2;
            PollTimeOut = 60;
        }
        else {
            do {
                Fail = false;
                Threads = GetIntInput("How many worker threads would you like?", true, false, true);
                if (Threads < 0 || Threads > 8) {
                    MyBase.Display("threads must be between 0 and 8"); //TOOD: make a hydrogen base CPU info object to get max threads
                    Fail = true;
                }
            } while (Fail);
            do {
                Fail = false;
                AdditionalLogging = GetIntInput("Would you like additional logging?\n1-Yes\n2-No", true, false, false);
                if (AdditionalLogging > 2) {
                    MyBase.Display("Please enter 1-Yes\nor\n2-No");
                    Fail = true;
                }
            } while (Fail);
            PollTimeOut = GetIntInput("What should the timeout be in seconds?", true, false, false);
            Fail = false;
            int changepath = GetIntInput("Would you like to change the base path?\n1-Yes\n2-No", true, false, false);
            if (changepath == 1) {
                NewPath = GetStringInput("Enter the new base path");
            }
        }


        Xeon::WebServer MyWebServer(Backlog, Buffer, Threads, false);
        MyWebServer.RegisterXEvent("getcharactersheet", CharacterSheet);
        MyWebServer.SetPatch(NewPath);
        if (AdditionalLogging == 1) {
            MyWebServer.ToggleDebug();
        }
        MyWebServer.SetPollTimeout(PollTimeOut);

        std::thread server_thread(runserver, &MyWebServer);
        Sleep(100);
        while (MyWebServer.IsRunning()) {
            MyBase.Display("What would you like to do?");
            MyBase.Display("1 - Stop Server");
            MyBase.Display("2 - Restart Server");
            MyBase.Display("3 - Analyze Memory");
            MyBase.Display("");
            cin >> Input;
            if (Input == "1") {
                MyWebServer.Stop();
                MyBase.Display("Finished stopping, going to sleep");
                Sleep(3000);
                system("cls");
                break;
            }
            else if (Input == "2") {
                MyWebServer.Stop();
                Sleep(3000);
                MyWebServer.Start();
                Input = "";
                system("cls");
            }
            else if (Input == "3") {
                MyBase.PrintPointers();
            }
        }
        while (MyWebServer.IsRunning()) {
            Sleep(10);
            continue;
        }
        if (server_thread.joinable()) {
            server_thread.join();
        }
        exit(0);
    }
#pragma endregion
#pragma endregion
}