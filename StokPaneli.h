#pragma once

namespace TupcuOtomasyonu {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::IO;
    using namespace System::Globalization;

    public ref class StokPaneli : public UserControl
    {
    private:

        ComboBox^ tupSec;
        NumericUpDown^ adet;
        NumericUpDown^ fiyat;
        DataGridView^ tablo;
        Label^ toplamLabel;

        array<String^>^ turler;
        array<int>^ stoklar;
        array<Decimal>^ fiyatlar;

        String^ dosya;

    public:

        StokPaneli()
        {
            turler = gcnew array<String^>
            {
                L"2 kg Piknik Tüpü",
                    L"12 kg Ev Tüpü",
                    L"45 kg Sanayi Tüpü"
            };

            stoklar = gcnew array<int>(3);
            fiyatlar = gcnew array<Decimal>(3);

            String^ klasor = Path::Combine(
                Environment::GetFolderPath(
                    Environment::SpecialFolder::LocalApplicationData),
                L"TupcuOtomasyonu");

            Directory::CreateDirectory(klasor);

            dosya = Path::Combine(klasor, L"stok.txt");

            this->BackColor = Color::FromArgb(11, 23, 39);
            this->Dock = DockStyle::Fill;
            this->AutoScroll = true;

            ArayuzOlustur();
            DosyaOku();
            Listele();
        }

    private:

        Label^ Yazi(
            Control^ alan,
            String^ metin,
            int x,
            int y,
            int boyut,
            bool kalin)
        {
            Label^ lbl = gcnew Label();

            lbl->Text = metin;

            lbl->Font = gcnew System::Drawing::Font(
                L"Segoe UI",
                (float)boyut,
                kalin ? FontStyle::Bold : FontStyle::Regular);

            lbl->ForeColor = Color::White;
            lbl->Location = Point(x, y);
            lbl->AutoSize = true;

            alan->Controls->Add(lbl);

            return lbl;
        }

        Button^ Buton(
            Control^ alan,
            String^ metin,
            int x,
            int y,
            int genislik,
            Color renk)
        {
            Button^ btn = gcnew Button();

            btn->Text = metin;
            btn->Location = Point(x, y);
            btn->Size = Drawing::Size(genislik, 42);

            btn->BackColor = renk;
            btn->ForeColor = Color::White;

            btn->Font = gcnew System::Drawing::Font(
                L"Segoe UI", 10, FontStyle::Bold);

            btn->FlatStyle = FlatStyle::Flat;
            btn->FlatAppearance->BorderSize = 0;
            btn->Cursor = Cursors::Hand;

            alan->Controls->Add(btn);

            return btn;
        }

        void ArayuzOlustur()
        {
            Yazi(this, L"Stok Yönetimi", 30, 25, 26, true);

            Label^ aciklama = Yazi(
                this,
                L"Tüp stoklarýný ve birim fiyatlarýný yönetin.",
                30, 75, 11, false);

            aciklama->ForeColor =
                Color::FromArgb(160, 175, 195);

            // SOL PANEL

            Panel^ sol = gcnew Panel();

            sol->Location = Point(30, 120);
            sol->Size = Drawing::Size(340, 540);
            sol->BackColor = Color::FromArgb(20, 34, 55);

            this->Controls->Add(sol);

            Yazi(sol, L"Stok Ýþlemleri", 20, 20, 18, true);

            Yazi(sol, L"Tüp Türü", 20, 75, 11, false);

            tupSec = gcnew ComboBox();

            tupSec->Location = Point(20, 105);
            tupSec->Size = Drawing::Size(300, 30);

            tupSec->DropDownStyle =
                ComboBoxStyle::DropDownList;

            for each (String ^ tur in turler)
            {
                tupSec->Items->Add(tur);
            }

            tupSec->SelectedIndex = 0;

            sol->Controls->Add(tupSec);

            Yazi(sol, L"Adet", 20, 155, 11, false);

            adet = gcnew NumericUpDown();

            adet->Location = Point(20, 185);
            adet->Size = Drawing::Size(300, 30);
            adet->Minimum = 1;
            adet->Maximum = 100000;
            adet->Value = 1;

            sol->Controls->Add(adet);

            Yazi(sol, L"Birim Fiyat (TL)",
                20, 235, 11, false);

            fiyat = gcnew NumericUpDown();

            fiyat->Location = Point(20, 265);
            fiyat->Size = Drawing::Size(300, 30);
            fiyat->DecimalPlaces = 2;
            fiyat->Maximum = 1000000;
            fiyat->Minimum = 0;

            sol->Controls->Add(fiyat);

            Button^ giris = Buton(
                sol, L"STOK GÝRÝÞÝ",
                20, 320, 300,
                Color::FromArgb(255, 122, 24));

            giris->Click += gcnew EventHandler(
                this, &StokPaneli::StokGiris);

            Button^ cikis = Buton(
                sol, L"STOK ÇIKIÞI",
                20, 375, 300,
                Color::FromArgb(185, 50, 65));

            cikis->Click += gcnew EventHandler(
                this, &StokPaneli::StokCikis);

            Button^ guncelle = Buton(
                sol, L"FÝYAT GÜNCELLE",
                20, 430, 300,
                Color::FromArgb(30, 110, 180));

            guncelle->Click += gcnew EventHandler(
                this, &StokPaneli::FiyatGuncelle);

            // SAG PANEL

            Panel^ sag = gcnew Panel();

            sag->Location = Point(390, 120);
            sag->Size = Drawing::Size(770, 540);
            sag->BackColor = Color::FromArgb(20, 34, 55);

            this->Controls->Add(sag);

            Yazi(sag, L"Mevcut Stok Listesi",
                20, 20, 18, true);

            toplamLabel = Yazi(
                sag, L"Toplam Stok: 0 adet",
                20, 65, 12, false);

            tablo = gcnew DataGridView();

            tablo->Location = Point(20, 110);
            tablo->Size = Drawing::Size(730, 350);

            tablo->BackgroundColor =
                Color::FromArgb(15, 26, 44);

            tablo->BorderStyle = System::Windows::Forms::BorderStyle::None;

            tablo->AllowUserToAddRows = false;
            tablo->AllowUserToDeleteRows = false;

            tablo->ReadOnly = true;
            tablo->RowHeadersVisible = false;
            tablo->MultiSelect = false;

            tablo->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;

            tablo->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;

            tablo->EnableHeadersVisualStyles = false;

            tablo->ColumnHeadersDefaultCellStyle->BackColor =
                Color::FromArgb(255, 122, 24);

            tablo->ColumnHeadersDefaultCellStyle->ForeColor =
                Color::White;

            tablo->DefaultCellStyle->BackColor =
                Color::FromArgb(30, 45, 65);

            tablo->DefaultCellStyle->ForeColor =
                Color::White;

            tablo->DefaultCellStyle->SelectionBackColor =
                Color::FromArgb(30, 110, 180);

            tablo->ColumnHeadersHeight = 40;
            tablo->RowTemplate->Height = 40;

            tablo->Columns->Add(L"No", L"No");
            tablo->Columns->Add(L"Tur", L"Tüp Türü");
            tablo->Columns->Add(L"Adet", L"Stok Adedi");
            tablo->Columns->Add(L"Fiyat", L"Birim Fiyat");
            tablo->Columns->Add(L"Durum", L"Stok Durumu");

            sag->Controls->Add(tablo);

            Label^ uyari = Yazi(
                sag,
                L"5 adet ve altýndaki stoklar kritik seviyededir.",
                20, 480, 10, false);

            uyari->ForeColor = Color::Orange;

            tupSec->SelectedIndexChanged +=
                gcnew EventHandler(
                    this, &StokPaneli::TurDegisti);
        }

        void TurDegisti(Object^ sender, EventArgs^ e)
        {
            int i = tupSec->SelectedIndex;

            if (i >= 0)
                fiyat->Value = fiyatlar[i];
        }

        void Listele()
        {
            tablo->Rows->Clear();

            Int64 toplam = 0;

            for (int i = 0; i < 3; i++)
            {
                String^ durum;

                if (stoklar[i] == 0)
                    durum = L"Stok Yok";
                else if (stoklar[i] <= 5)
                    durum = L"Kritik Stok";
                else
                    durum = L"Yeterli";

                int satir = tablo->Rows->Add(
                    (i + 1).ToString(),
                    turler[i],
                    stoklar[i].ToString(),
                    fiyatlar[i].ToString(L"N2") + L" TL",
                    durum);

                if (stoklar[i] <= 5)
                {
                    tablo->Rows[satir]->Cells[4]
                        ->Style->ForeColor = Color::OrangeRed;
                }
                else
                {
                    tablo->Rows[satir]->Cells[4]
                        ->Style->ForeColor = Color::LightGreen;
                }

                toplam += stoklar[i];
            }

            toplamLabel->Text =
                L"Toplam Stok: " +
                toplam.ToString() + L" adet";

            TurDegisti(nullptr, nullptr);
        }

        void StokGiris(Object^ sender, EventArgs^ e)
        {
            int i = tupSec->SelectedIndex;

            if (i < 0)
                return;

            int miktar = Decimal::ToInt32(adet->Value);

            if (stoklar[i] > Int32::MaxValue - miktar)
            {
                MessageBox::Show(L"Stok sýnýrý aþýldý.");
                return;
            }

            int eskiStok = stoklar[i];

            stoklar[i] += miktar;

            if (!DosyaKaydet())
            {
                stoklar[i] = eskiStok;
                return;
            }

            Listele();

            MessageBox::Show(
                L"Stok giriþi baþarýyla yapýldý.");
        }

        void StokCikis(Object^ sender, EventArgs^ e)
        {
            int i = tupSec->SelectedIndex;

            if (i < 0)
                return;

            int miktar = Decimal::ToInt32(adet->Value);

            if (miktar > stoklar[i])
            {
                MessageBox::Show(
                    L"Yetersiz stok!",
                    L"Uyarý",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning);

                return;
            }

            int eskiStok = stoklar[i];

            stoklar[i] -= miktar;

            if (!DosyaKaydet())
            {
                stoklar[i] = eskiStok;
                return;
            }

            Listele();

            MessageBox::Show(
                L"Stok çýkýþý baþarýyla yapýldý.");
        }

        void FiyatGuncelle(Object^ sender, EventArgs^ e)
        {
            int i = tupSec->SelectedIndex;

            if (i < 0)
                return;

            if (fiyat->Value <= Decimal::Zero)
            {
                MessageBox::Show(
                    L"Geçerli bir fiyat giriniz.");

                return;
            }

            Decimal eskiFiyat = fiyatlar[i];

            fiyatlar[i] = fiyat->Value;

            if (!DosyaKaydet())
            {
                fiyatlar[i] = eskiFiyat;
                return;
            }

            Listele();

            MessageBox::Show(
                L"Birim fiyat güncellendi.");
        }

        bool DosyaKaydet()
        {
            try
            {
                array<String^>^ satirlar =
                    gcnew array<String^>(3);

                for (int i = 0; i < 3; i++)
                {
                    satirlar[i] =
                        stoklar[i].ToString() + L";" +
                        fiyatlar[i].ToString(
                            CultureInfo::InvariantCulture);
                }

                File::WriteAllLines(dosya, satirlar);

                return true;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    L"Kayýt hatasý: " + ex->Message);

                return false;
            }
        }

        void DosyaOku()
        {
            if (!File::Exists(dosya))
                return;

            try
            {
                array<String^>^ satirlar =
                    File::ReadAllLines(dosya);

                array<int>^ okunanStok =
                    gcnew array<int>(3);

                array<Decimal>^ okunanFiyat =
                    gcnew array<Decimal>(3);

                if (satirlar->Length != 3)
                    throw gcnew FormatException(
                        L"Geçersiz stok dosyasý.");

                for (int i = 0; i < 3; i++)
                {
                    array<String^>^ parca =
                        satirlar[i]->Split(
                            gcnew array<wchar_t>{ L';' });

                    if (parca->Length != 2)
                        throw gcnew FormatException();

                    okunanStok[i] = Int32::Parse(parca[0]);

                    okunanFiyat[i] = Decimal::Parse(
                        parca[1],
                        CultureInfo::InvariantCulture);

                    if (okunanStok[i] < 0 ||
                        okunanFiyat[i] < Decimal::Zero ||
                        okunanFiyat[i] > fiyat->Maximum)
                    {
                        throw gcnew FormatException();
                    }
                }

                stoklar = okunanStok;
                fiyatlar = okunanFiyat;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    L"Stok dosyasý okunamadý: " +
                    ex->Message);

                this->Enabled = false;
            }
        }
    };
}