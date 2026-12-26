#pragma once

inline bool isResident(unsigned model) {
    switch (model) {
    case 0x9854FB06: // A_F_M_ARMTOWNFOLK_01
    case 0x2ECE27FA: // A_F_M_ArmTownfolk_02
    case 0x6A01E5AF: // A_F_M_AsbTownfolk_01
    case 0x68D9612B: // A_F_M_BlWTownfolk_01
    case 0x5EAF4CD7: // A_F_M_BlWTownfolk_02
    case 0x7991217C: // A_F_M_GuaTownfolk_01
    case 0xFC3C9932: // A_F_M_LagTownfolk_01
    case 0x98A1C808: // A_F_M_LowerSDTownfolk_01
    case 0x88BB283B: // A_F_M_LowerSDTownfolk_02
    case 0x777905B7: // A_F_M_LowerSDTownfolk_03
    case 0x26F2C9A7: // A_F_M_MiddleSDTownfolk_01
    case 0x37556A6C: // A_F_M_MiddleSDTownfolk_02
    case 0xC29280E8: // A_F_M_MiddleSDTownfolk_03
    case 0x2029479B: // A_F_M_RhdTownfolk_01
    case 0x7108E959: // A_F_M_RhdTownfolk_02
    case 0xAD789542: // A_F_M_StrTownfolk_01
    case 0x0C6E57DB: // A_F_M_TumTownfolk_01
    case 0xB545A97B: // A_F_M_TumTownfolk_02
    case 0xF666E887: // A_F_M_ValTownfolk_01
    case 0x008F4AD5: // A_F_M_VhtTownfolk_01
    case 0xF7E2135D: // A_F_M_WapTownfolk_01
    case 0xA0600CFB: // A_F_O_GuaTownfolk_01
    case 0x17C91016: // A_F_O_LagTownfolk_01
    case 0x837B740E: // A_F_O_WAPTOWNFOLK_01
    case 0xCF7E73BE: // A_M_M_ARMTOWNFOLK_01
    case 0xC137D731: // a_m_m_armTOWNFOLK_02
    case 0x0B54641C: // A_M_M_AsbTownfolk_01
    case 0xA5E02A13: // A_M_M_ASBTOWNFOLK_01_LABORER
    case 0xC509B26F: // A_M_M_BlWLaborer_01
    case 0xDBC6DFE9: // A_M_M_BlWLaborer_02
    case 0xD10CE853: // A_M_M_BlWTownfolk_01
    case 0x0D4DB92F: // A_M_M_GuaTownfolk_01
    case 0xBD48CFD4: // A_M_M_LagTownfolk_01
    case 0xE40C9EB8: // A_M_M_LowerSDTownfolk_01
    case 0x82AF5BFB: // A_M_M_LowerSDTownfolk_02
    case 0x7F2FF3A2: // A_M_M_MiddleSDTownfolk_01
    case 0x6E8E525F: // A_M_M_MiddleSDTownfolk_02
    case 0x20C236C8: // A_M_M_MiddleSDTownfolk_03
    case 0x9881BCFA: // A_M_M_NbxLaborers_01
    case 0x3A489018: // A_M_M_RhdTownfolk_01
    case 0x009F6A48: // A_M_M_RHDTOWNFOLK_01_LABORER
    case 0x6833EBEE: // A_M_M_RhdTownfolk_02
    case 0xD0EEF17B: // A_M_M_SDLaborers_02
    case 0x9E51CBEB: // A_M_M_StrLaborer_01
    case 0x4335A6E5: // A_M_M_StrTownfolk_01
    case 0x1C9C6388: // A_M_M_TumTownfolk_01
    case 0x39A29D9C: // A_M_M_TumTownfolk_02
    case 0x1F52F239: // A_M_M_ValFarmer_01
    case 0xDC64F897: // A_M_M_ValLaborer_01
    case 0x838F50CE: // A_M_M_ValTownfolk_01
    case 0x9550F451: // A_M_M_ValTownfolk_02
    case 0x36C66682: // A_M_M_VhtTownfolk_01
    case 0x153790EE: // A_M_O_GuaTownfolk_01
    case 0xD02B6700: // A_M_O_LagTownfolk_01
    case 0x8C850F6C: // A_M_O_WAPTOWNFOLK_01
        return true;
    default: return false;
    }
}
