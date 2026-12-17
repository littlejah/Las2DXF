object Form1: TForm1
  Left = 421
  Top = 119
  Width = 729
  Height = 437
  Caption = 'pli'
  Color = clBtnFace
  Font.Charset = RUSSIAN_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object Label_FileName: TLabel
    Left = 32
    Top = 24
    Width = 54
    Height = 13
    Caption = #1053#1077#1090' '#1092#1072#1081#1083#1072
  end
  object Label1: TLabel
    Left = 256
    Top = 48
    Width = 120
    Height = 13
    Caption = #1042#1077#1088#1090#1080#1082#1072#1083#1100#1085#1099#1081' '#1084#1072#1089#1096#1090#1072#1073
  end
  object Button_OpenFile: TButton
    Left = 456
    Top = 16
    Width = 75
    Height = 25
    Caption = #1054#1090#1082#1088#1099#1090#1100
    TabOrder = 0
    OnClick = Button_OpenFileClick
  end
  object PageControl1: TPageControl
    Left = 16
    Top = 104
    Width = 513
    Height = 289
    ActivePage = TabSheet3
    TabIndex = 2
    TabOrder = 1
    object TabSheet1: TTabSheet
      Caption = #1048#1089#1093#1086#1076#1085#1099#1077' '#1076#1072#1085#1085#1099#1077
      object WellDataGrid: TStringGrid
        Left = 0
        Top = 12
        Width = 505
        Height = 229
        ColCount = 4
        DefaultRowHeight = 16
        RowCount = 10
        FixedRows = 0
        TabOrder = 0
        ColWidths = (
          64
          64
          187
          170)
        RowHeights = (
          16
          16
          16
          16
          16
          16
          16
          16
          16
          16)
      end
    end
    object TabSheet2: TTabSheet
      Caption = #1050#1088#1080#1074#1099#1077
      ImageIndex = 1
      object CurveGrid: TStringGrid
        Left = 16
        Top = 24
        Width = 361
        Height = 105
        ColCount = 4
        DefaultRowHeight = 16
        Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing]
        TabOrder = 0
        OnExit = CurveGridExit
      end
    end
    object TabSheet3: TTabSheet
      Caption = #1044#1072#1085#1085#1099#1077
      ImageIndex = 2
      object CurveDataGrid: TStringGrid
        Left = 16
        Top = 8
        Width = 465
        Height = 233
        ColCount = 1
        DefaultRowHeight = 16
        FixedCols = 0
        TabOrder = 0
      end
    end
  end
  object VScale_box: TComboBox
    Left = 384
    Top = 48
    Width = 145
    Height = 21
    ItemHeight = 13
    ItemIndex = 1
    TabOrder = 2
    Text = '1:100'
    Items.Strings = (
      '1:50'
      '1:100'
      '1:200'
      '1:500'
      '1:1000'
      '1:2000'
      '1:5000')
  end
  object DXF_exportbutt: TButton
    Left = 456
    Top = 72
    Width = 75
    Height = 25
    Caption = 'DXF'
    TabOrder = 3
    OnClick = DXF_exportbuttClick
  end
  object Button1: TButton
    Left = 536
    Top = 128
    Width = 169
    Height = 25
    Caption = #1048#1085#1074#1077#1088#1090#1080#1088#1086#1074#1072#1090#1100' '#1075#1083#1091#1073#1080#1085#1099
    TabOrder = 4
    OnClick = Button1Click
  end
  object OpenDialog1: TOpenDialog
    Filter = #1055#1088#1086#1077#1082#1090' las|*.las'
    Left = 376
    Top = 16
  end
  object SaveDialog1: TSaveDialog
    Left = 408
    Top = 16
  end
end
