object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 660
  ClientWidth = 972
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -13
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poDesigned
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  PixelsPerInch = 120
  TextHeight = 16
  object GroupBoxNRL: TGroupBox
    Left = 192
    Top = 0
    Width = 337
    Height = 329
    Caption = ' NRL '
    TabOrder = 0
  end
  object GroupBoxPP: TGroupBox
    Left = 8
    Top = 328
    Width = 521
    Height = 329
    Caption = ' PP '
    TabOrder = 1
  end
  object GB_PC: TGroupBox
    Left = 536
    Top = 0
    Width = 433
    Height = 657
    Caption = ' PC '
    TabOrder = 2
    object SB_PC_On: TSpeedButton
      Left = 24
      Top = 24
      Width = 55
      Height = 33
      GroupIndex = 1
      Caption = 'ON'
      OnClick = SB_PC_OnClick
    end
    object SB_PC_Off: TSpeedButton
      Left = 96
      Top = 24
      Width = 57
      Height = 33
      GroupIndex = 1
      Down = True
      Caption = 'OFF'
    end
    object LB_RxCntPC: TLabel
      Left = 360
      Top = 32
      Width = 6
      Height = 16
      Caption = '?'
    end
    object GB_TH: TGroupBox
      Left = 176
      Top = 9
      Width = 137
      Height = 49
      Caption = ' Threshold '
      TabOrder = 0
      object Label1: TLabel
        Left = 8
        Top = 24
        Width = 7
        Height = 16
        Caption = '1'
      end
      object Label2: TLabel
        Left = 72
        Top = 24
        Width = 7
        Height = 16
        Caption = '2'
      end
      object ED_TH1: TEdit
        Left = 16
        Top = 18
        Width = 25
        Height = 24
        ReadOnly = True
        TabOrder = 0
        Text = '10'
      end
      object ED_TH2: TEdit
        Left = 80
        Top = 18
        Width = 25
        Height = 24
        ReadOnly = True
        TabOrder = 1
        Text = '10'
      end
      object UD_TH1: TUpDown
        Left = 41
        Top = 18
        Width = 19
        Height = 24
        Associate = ED_TH1
        Min = 1
        Max = 40
        Position = 10
        TabOrder = 2
      end
      object UD_TH2: TUpDown
        Left = 105
        Top = 18
        Width = 19
        Height = 24
        Associate = ED_TH2
        Min = 1
        Max = 40
        Position = 10
        TabOrder = 3
      end
    end
    object P_H3EN: TPanel
      Left = 320
      Top = 24
      Width = 33
      Height = 33
      BevelWidth = 2
      Caption = 'H3'
      TabOrder = 1
      OnClick = P_H3ENClick
    end
  end
  object GroupBox8: TGroupBox
    Left = 16
    Top = 16
    Width = 161
    Height = 121
    Caption = ' Interface '
    TabOrder = 3
    object Label_StatusUS: TLabel
      Left = 16
      Top = 56
      Width = 6
      Height = 16
      Caption = '?'
    end
    object ComboBox_COMM: TComboBox
      Left = 8
      Top = 19
      Width = 145
      Height = 24
      Style = csDropDownList
      TabOrder = 0
      OnChange = ComboBox_COMMChange
    end
    object Button_UpadteCommList: TButton
      Left = 63
      Top = 51
      Width = 90
      Height = 25
      Caption = 'Update list'
      TabOrder = 1
      OnClick = Button_UpadteCommListClick
    end
    object Button1: TButton
      Left = 8
      Top = 88
      Width = 145
      Height = 25
      Caption = 'Pure'
      TabOrder = 2
      OnClick = Button1Click
    end
  end
  object Timer1: TTimer
    Interval = 50
    OnTimer = Timer1Timer
    Left = 16
    Top = 184
  end
end
