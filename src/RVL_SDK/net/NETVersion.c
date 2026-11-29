#if VERSION == RMGE01
char* NETRexPPCVersionPrintableString = "<< REX-PPC 2.0.202.0 (RevoEX-2.0RC2) REL 070808183204 >>";
#else
char* NETRexPPCVersionPrintableString = "<< REX-PPC 2.1.255.1 (RevoEX-2.1plus) REL 080313085908 >>";
#endif

#pragma force_active on
char* NETGetRexPPCVersionPrintable(void) {
    return NETRexPPCVersionPrintableString;
}
