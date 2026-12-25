#pragma once

#include "SatisPaneli.h"
#include "SatisGrafigi.h"
#include "MusteriPaneli.h"
#include "StokPaneli.h"

namespace TupcuOtomasyonu {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;

    public ref class AnaForm : public Form
    {
    public:
        AnaForm(void)
        {
            InitializeComponent();
            ArayuzOlustur();
        }

    protected:
        ~AnaForm()
        {
            if (components)
                delete components;
        }

    private:

        System::ComponentModel::Container^ components;

        Panel^ solMenu;
        Panel^ ustPanel;
        Panel^ icerikPaneli;

        array<Control^>^ anaSayfaKontrolleri;

        SatisPaneli^ hizliSatis;
        SatisGrafigi^ grafik;
        Label^ musteriDegeri;
        Label^ stokDegeri;
        Label^ satisDegeri;
        Label^ tutarDegeri;

#pragma region Windows Form Designer generated code

        void InitializeComponent(void)
        {
            this->SuspendLayout();

            this->AutoScaleMode =
                System::Windows::Forms::AutoScaleMode::Font;

            this->ClientSize = Drawing::Size(1440, 900);

            this->Name = L"AnaForm";

            this->Text =
                L"Tüpçü Stok ve Müşteri Takip Otomasyonu";

            this->StartPosition =
                FormStartPosition::CenterScreen;

            this->WindowState =
                FormWindowState::Maximized;

            this->ResumeLayout(false);
        }

#pragma endregion

        // AKTIF MENU RENGI

        void AktifMenu(Button^ secilen)
        {
            for each (Control ^ kontrol in solMenu->Controls)
            {
                Button^ buton =
                    dynamic_cast<Button^>(kontrol);

                if (buton != nullptr)
                {
                    buton->BackColor =
                        Color::FromArgb(24, 39, 61);
                }
            }

            secilen->BackColor =
                Color::FromArgb(255, 122, 24);
        }

        // MUSTERI YONETIMI

        void MusteriYonetimiAc(Object^ sender, EventArgs^ e)
        {
            AktifMenu(safe_cast<Button^>(sender));

            if (anaSayfaKontrolleri == nullptr)
            {
                icerikPaneli->AutoScrollPosition =
                    Point(0, 0);

                anaSayfaKontrolleri =
                    gcnew array<Control^>(
                        icerikPaneli->Controls->Count);

                icerikPaneli->Controls->CopyTo(
                    anaSayfaKontrolleri, 0);
            }

            icerikPaneli->Controls->Clear();

            icerikPaneli->AutoScrollPosition =
                Point(0, 0);

            MusteriPaneli^ musteriPaneli =
                gcnew MusteriPaneli();

            musteriPaneli->Dock = DockStyle::Fill;

            icerikPaneli->Controls->Add(musteriPaneli);
        }
        void SatisGecmisiAc(Object^ sender, EventArgs^ e)
        {
            AktifMenu(safe_cast<Button^>(sender));

            if (anaSayfaKontrolleri == nullptr)
            {
                anaSayfaKontrolleri =
                    gcnew array<Control^>(
                        icerikPaneli->Controls->Count);

                icerikPaneli->Controls->CopyTo(
                    anaSayfaKontrolleri, 0);
            }

            icerikPaneli->Controls->Clear();

            icerikPaneli->AutoScrollPosition = Point(0, 0);

            YaziOlustur(
                icerikPaneli,
                L"Satış Geçmişi",
                30, 25, 28, Color::White, true);

            YaziOlustur(
                icerikPaneli,
                L"Gerçekleştirilen satışların kayıtlarını görüntüleyin.",
                32, 80, 11,
                Color::FromArgb(170, 185, 205), false);
            DataGridView^ tablo = gcnew DataGridView();

            tablo->Location = Point(30, 125);
            tablo->Size = Drawing::Size(1120, 520);

            tablo->BackgroundColor = Color::FromArgb(20, 34, 55);
            tablo->BorderStyle = BorderStyle::None;

            tablo->ReadOnly = true;
            tablo->AllowUserToAddRows = false;
            tablo->AllowUserToDeleteRows = false;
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

            tablo->ColumnHeadersDefaultCellStyle->Font =
                gcnew Drawing::Font(
                    L"Segoe UI", 11, FontStyle::Bold);

            tablo->ColumnHeadersHeight = 42;

            tablo->DefaultCellStyle->BackColor =
                Color::FromArgb(29, 46, 72);

            tablo->DefaultCellStyle->ForeColor =
                Color::White;

            tablo->DefaultCellStyle->SelectionBackColor =
                Color::FromArgb(30, 105, 175);

            tablo->DefaultCellStyle->SelectionForeColor =
                Color::White;

            tablo->DefaultCellStyle->Font =
                gcnew Drawing::Font(L"Segoe UI", 10);

            tablo->AlternatingRowsDefaultCellStyle->BackColor =
                Color::FromArgb(24, 40, 64);

            tablo->RowTemplate->Height = 40;

            tablo->GridColor = Color::FromArgb(55, 72, 95);

            tablo->Columns->Add(L"tarih", L"Satış Tarihi");
            tablo->Columns->Add(L"musteri", L"Müşteri");
            tablo->Columns->Add(L"tur", L"Tüp Türü");
            tablo->Columns->Add(L"adet", L"Adet");
            tablo->Columns->Add(L"fiyat", L"Birim Fiyat");
            tablo->Columns->Add(L"toplam", L"Toplam Tutar");

            icerikPaneli->Controls->Add(tablo);
            try
            {
                for each (String ^ satir in SatisPaneli::Kayitlar())
                {
                    array<String^>^ p =
                        satir->Split(gcnew array<wchar_t>{ L';' });

                    if (p->Length == 6)
                    {
                        tablo->Rows->Add(
                            gcnew array<Object^>
                        {
                            p[0],
                                p[1],
                                p[2],
                                p[3],
                                p[4] + L" TL",
                                p[5] + L" TL"
                        });
                    }
                }
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    L"Satış kayıtları okunamadı: " + ex->Message);
            }
        }

        // ANA SAYFAYA DONUS
        void StokYonetimiAc(Object^ sender, EventArgs^ e)
        {
            AktifMenu(safe_cast<Button^>(sender));

            if (anaSayfaKontrolleri == nullptr)
            {
                anaSayfaKontrolleri =
                    gcnew array<Control^>(
                        icerikPaneli->Controls->Count);

                icerikPaneli->Controls->CopyTo(
                    anaSayfaKontrolleri, 0);
            }

            icerikPaneli->Controls->Clear();

            icerikPaneli->AutoScrollPosition = Point(0, 0);

            StokPaneli^ stokPaneli = gcnew StokPaneli();

            stokPaneli->Dock = DockStyle::Fill;

            icerikPaneli->Controls->Add(stokPaneli);
        }
        array<int>^ StokVerileriniOku()
        {
            array<int>^ stok = gcnew array<int>(3);

            String^ klasor = System::IO::Path::Combine(
                Environment::GetFolderPath(
                    Environment::SpecialFolder::LocalApplicationData),
                L"TupcuOtomasyonu");

            String^ dosya = System::IO::Path::Combine(
                klasor, L"stok.txt");

            if (!System::IO::File::Exists(dosya))
                return stok;

            array<String^>^ satirlar =
                System::IO::File::ReadAllLines(dosya);

            for (int i = 0; i < 3 && i < satirlar->Length; i++)
            {
                array<String^>^ parca =
                    satirlar[i]->Split(gcnew array<wchar_t>{ L';' });

                int adet = 0;

                if (Int32::TryParse(parca[0], adet) && adet >= 0)
                    stok[i] = adet;
            }

            return stok;
        }

        void StokBilgileriniGuncelle()
        {
            array<int>^ stok = StokVerileriniOku();

            int toplam = stok[0] + stok[1] + stok[2];

            stokDegeri->Text = toplam.ToString();
            Control^ eski = icerikPaneli->Controls[L"StokDurumPaneli"];
            if (eski != nullptr)
            {
                icerikPaneli->Controls->Remove(eski);
                delete eski;
                StokPaneliOlustur();
            }
            if (hizliSatis != nullptr) hizliSatis->StokYenile();
            if (grafik != nullptr) grafik->VerileriGuncelle(SatisPaneli::HaftalikSatis());
            satisDegeri->Text = SatisPaneli::BugunkuSatis().ToString();
            tutarDegeri->Text = SatisPaneli::ToplamSatis().ToString(L"N2") + L" TL";
        }
        void AnaSayfaAc(Object^ sender, EventArgs^ e)
        {
            AktifMenu(safe_cast<Button^>(sender));

            if (anaSayfaKontrolleri == nullptr)
                return;
            icerikPaneli->Controls->Clear();

            icerikPaneli->AutoScrollPosition =
                Point(0, 0);

            icerikPaneli->Controls->AddRange(
                anaSayfaKontrolleri);

            anaSayfaKontrolleri = nullptr;
            StokBilgileriniGuncelle();

            icerikPaneli->AutoScrollPosition =
                Point(0, 0);
        }

        void YeniSayfa(Object^ sender, String^ baslik, String^ aciklama)
        {
            AktifMenu(safe_cast<Button^>(sender));
            icerikPaneli->AutoScrollPosition = Point(0, 0);
            if (anaSayfaKontrolleri == nullptr)
            {
                anaSayfaKontrolleri = gcnew array<Control^>(icerikPaneli->Controls->Count);
                icerikPaneli->Controls->CopyTo(anaSayfaKontrolleri, 0);
            }
            icerikPaneli->Controls->Clear();
            icerikPaneli->AutoScrollPosition = Point(0, 0);
            YaziOlustur(icerikPaneli, baslik, 30, 25, 28, Color::White, true);
            YaziOlustur(icerikPaneli, aciklama, 32, 80, 11,
                Color::FromArgb(170, 185, 205), false);
        }

        void SatisIslemleriAc(Object^ sender, EventArgs^ e)
        {
            YeniSayfa(sender, L"Satış İşlemleri", L"Müşteri ve tüp seçerek satış yapın.");
            SatisPaneli^ panel = gcnew SatisPaneli();
            panel->Location = Point(30, 125);
            icerikPaneli->Controls->Add(panel);
            panel->StokYenile();
            panel->SatisTamamlandi += gcnew EventHandler(this, &AnaForm::SatisGuncelle);
        }

        void RaporlarAc(Object^ sender, EventArgs^ e)
        {
            YeniSayfa(sender, L"Raporlar", L"Satış ve stok istatistiklerini inceleyin.");
            try
            {
                Int64 toplamAdet = 0;
                for each (String ^ satir in SatisPaneli::Kayitlar())
                {
                    array<String^>^ p = satir->Split(gcnew array<wchar_t>{ L';' });
                    int adet = 0;
                    if (p->Length == 6 && Int32::TryParse(p[3], adet) && adet > 0)
                        toplamAdet += adet;
                }
                array<int>^ stok = StokVerileriniOku();
                int toplamStok = stok[0] + stok[1] + stok[2];
                IstatistikKarti(L"Satılan Tüp Adedi", toplamAdet.ToString(), 30, 125, Color::FromArgb(20, 70, 115));
                IstatistikKarti(L"Bugünkü Satış", SatisPaneli::BugunkuSatis().ToString(), 315, 125, Color::FromArgb(15, 100, 75));
                IstatistikKarti(L"Toplam Stok", toplamStok.ToString(), 600, 125, Color::FromArgb(75, 45, 130));
                IstatistikKarti(L"Toplam Satış Tutarı", SatisPaneli::ToplamSatis().ToString(L"N2") + L" TL", 885, 125, Color::FromArgb(135, 85, 25));
                StokPaneliOlustur();
                SatisGrafigi^ raporGrafik = gcnew SatisGrafigi();
                raporGrafik->Location = Point(30, 600);
                icerikPaneli->Controls->Add(raporGrafik);
                raporGrafik->VerileriGuncelle(SatisPaneli::HaftalikSatis());
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(L"Rapor okunamadı: " + ex->Message);
            }
        }

        void AyarlarAc(Object^ sender, EventArgs^ e)
        {
            YeniSayfa(sender, L"Ayarlar", L"Sistem bilgileri ve veri yedekleme.");
            YaziOlustur(icerikPaneli, L"Tüpçü Stok ve Müşteri Takip Otomasyonu", 30, 135, 18, Color::White, true);
            YaziOlustur(icerikPaneli, L"Sürüm: 1.0 | C++ / Windows Forms", 30, 180, 12, Color::White, false);
            YaziOlustur(icerikPaneli, L"Verilerinizi seçtiğiniz klasöre yedekleyebilirsiniz.", 30, 230, 12, Color::White, false);
            Button^ yedek = gcnew Button();
            yedek->Text = L"VERİLERİ YEDEKLE";
            yedek->Location = Point(30, 280);
            yedek->Size = Drawing::Size(300, 50);
            yedek->BackColor = Color::FromArgb(255, 122, 24);
            yedek->ForeColor = Color::White;
            yedek->FlatStyle = FlatStyle::Flat;
            yedek->Click += gcnew EventHandler(this, &AnaForm::Yedekle);
            icerikPaneli->Controls->Add(yedek);
        }

        void Yedekle(Object^ sender, EventArgs^ e)
        {
            FolderBrowserDialog^ sec = gcnew FolderBrowserDialog();
            try
            {
                if (sec->ShowDialog() == System::Windows::Forms::DialogResult::OK)
                {
                    String^ kaynak = System::IO::Path::Combine(Environment::GetFolderPath(Environment::SpecialFolder::LocalApplicationData), L"TupcuOtomasyonu");
                    if (!System::IO::Directory::Exists(kaynak))
                    {
                        MessageBox::Show(L"Yedeklenecek veri klasörü bulunamadı.");
                        return;
                    }
                    String^ hedef = System::IO::Path::Combine(sec->SelectedPath, L"TupcuYedek_" + Guid::NewGuid().ToString(L"N"));
                    System::IO::Directory::CreateDirectory(hedef);
                    int sayi = 0;
                    for each (String ^ dosya in System::IO::Directory::GetFiles(kaynak, L"*.txt"))
                    {
                        System::IO::File::Copy(dosya, System::IO::Path::Combine(hedef, System::IO::Path::GetFileName(dosya)));
                        sayi++;
                    }
                    MessageBox::Show(sayi.ToString() + L" dosya yedeklendi: " + hedef);
                }
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(L"Yedekleme tamamlanamadı: " + ex->Message);
            }
            finally { delete sec; }
        }

        // ANA ARAYUZ

        void ArayuzOlustur()
        {
            this->BackColor =
                Color::FromArgb(11, 21, 38);

            this->ForeColor = Color::White;

            this->Font =
                gcnew Drawing::Font(L"Segoe UI", 10);

            // SOL MENU

            solMenu = gcnew Panel();

            solMenu->Dock = DockStyle::Left;

            solMenu->Width = 250;

            solMenu->BackColor =
                Color::FromArgb(16, 28, 48);

            // UST PANEL

            ustPanel = gcnew Panel();

            ustPanel->Dock = DockStyle::Top;

            ustPanel->Height = 85;

            ustPanel->BackColor =
                Color::FromArgb(20, 34, 55);

            // ICERIK PANELI

            icerikPaneli = gcnew Panel();

            icerikPaneli->Dock = DockStyle::Fill;

            icerikPaneli->AutoScroll = true;

            icerikPaneli->BackColor =
                Color::FromArgb(11, 21, 38);

            this->Controls->Add(icerikPaneli);
            this->Controls->Add(ustPanel);
            this->Controls->Add(solMenu);

            // LOGO

            Label^ logo = gcnew Label();

            logo->Text = L"TÜPÇÜ\nOTOMASYONU";

            logo->Font = gcnew Drawing::Font(
                L"Segoe UI", 20, FontStyle::Bold);

            logo->ForeColor =
                Color::FromArgb(255, 122, 24);

            logo->Location = Point(20, 25);

            logo->Size = Drawing::Size(220, 85);

            solMenu->Controls->Add(logo);

            // MENU BUTONLARI

            Button^ anaSayfaButonu =
                MenuButonu(L"Ana Sayfa", 140, true);

            anaSayfaButonu->Click += gcnew EventHandler(
                this, &AnaForm::AnaSayfaAc);

            Button^ musteriButonu =
                MenuButonu(L"Müşteri Yönetimi", 200, false);

            musteriButonu->Click += gcnew EventHandler(
                this, &AnaForm::MusteriYonetimiAc);

            Button^ stokButonu =
                MenuButonu(L"Stok Yönetimi", 260, false);

            stokButonu->Click += gcnew EventHandler(
                this, &AnaForm::StokYonetimiAc);

            Button^ satisButonu = MenuButonu(L"Satış İşlemleri", 320, false);
            satisButonu->Click += gcnew EventHandler(this, &AnaForm::SatisIslemleriAc);

            Button^ gecmisButonu =
                MenuButonu(L"Satış Geçmişi", 380, false);

            gecmisButonu->Click += gcnew EventHandler(
                this, &AnaForm::SatisGecmisiAc);

            Button^ raporButonu = MenuButonu(L"Raporlar", 440, false);
            raporButonu->Click += gcnew EventHandler(this, &AnaForm::RaporlarAc);

            Button^ ayarButonu = MenuButonu(L"Ayarlar", 500, false);
            ayarButonu->Click += gcnew EventHandler(this, &AnaForm::AyarlarAc);

            Button^ cikis =
                MenuButonu(L"Çıkış", 580, false);

            cikis->Click += gcnew EventHandler(
                this, &AnaForm::CikisTiklandi);

            // UST BASLIK

            YaziOlustur(
                ustPanel,
                L"Tüpçü Stok ve Müşteri Takip Otomasyonu",
                25, 20, 20, Color::White, true);

            // HOS GELDINIZ

            YaziOlustur(
                icerikPaneli,
                L"Hoş Geldiniz!",
                30, 20, 26, Color::White, true);

            YaziOlustur(
                icerikPaneli,
                L"Tüpçü otomasyon sistemine hoş geldiniz.",
                32, 70, 11,
                Color::FromArgb(170, 185, 205), false);

            // ISTATISTIK KARTLARI

            musteriDegeri = IstatistikKarti(
                L"Toplam Müşteri", L"0",
                30, 115,
                Color::FromArgb(20, 70, 115));

            stokDegeri = IstatistikKarti(
                L"Toplam Stok", L"0",
                315, 115,
                Color::FromArgb(75, 45, 130));

            satisDegeri = IstatistikKarti(
                L"Bugünkü Satış", L"0",
                600, 115,
                Color::FromArgb(15, 100, 75));

            tutarDegeri = IstatistikKarti(
                L"Toplam Satış Tutarı", L"0,00 TL",
                885, 115,
                Color::FromArgb(135, 85, 25));

            // STOK PANELI

            StokPaneliOlustur();

            // HIZLI SATIS PANELI

            hizliSatis =
                gcnew SatisPaneli();

            hizliSatis->Location = Point(30, 600);

            icerikPaneli->Controls->Add(hizliSatis);

            // HAFTALIK SATIS GRAFIGI

            grafik =
                gcnew SatisGrafigi();

            grafik->Location = Point(600, 600);

            icerikPaneli->Controls->Add(grafik);
            hizliSatis->SatisTamamlandi += gcnew EventHandler(this, &AnaForm::SatisGuncelle);
            StokBilgileriniGuncelle();
        }

        void SatisGuncelle(Object^ sender, EventArgs^ e)
        {
            StokBilgileriniGuncelle();
        }

        // YAZI OLUSTURMA FONKSIYONU

        Label^ YaziOlustur(
            Control^ alan,
            String^ metin,
            int x,
            int y,
            int punto,
            Color renk,
            bool kalin)
        {
            Label^ yazi = gcnew Label();

            yazi->Text = metin;

            yazi->Location = Point(x, y);

            yazi->AutoSize = true;

            yazi->ForeColor = renk;

            yazi->Font = gcnew Drawing::Font(
                L"Segoe UI",
                punto,
                kalin ? FontStyle::Bold :
                FontStyle::Regular);

            alan->Controls->Add(yazi);

            return yazi;
        }

        // ISTATISTIK KARTI

        Label^ IstatistikKarti(
            String^ baslik,
            String^ deger,
            int x,
            int y,
            Color renk)
        {
            Panel^ kart = gcnew Panel();

            kart->Location = Point(x, y);

            kart->Size = Drawing::Size(265, 125);

            kart->BackColor = renk;

            YaziOlustur(
                kart, baslik,
                18, 18, 12, Color::White, true);

            Label^ degerLabel = YaziOlustur(
                kart, deger,
                18, 55, 26, Color::White, true);

            Panel^ serit = gcnew Panel();

            serit->Dock = DockStyle::Bottom;

            serit->Height = 5;

            serit->BackColor =
                ControlPaint::Light(renk);

            kart->Controls->Add(serit);

            icerikPaneli->Controls->Add(kart);

            return degerLabel;
        }

        // STOK DURUM PANELI

        void StokPaneliOlustur()
        {
            Panel^ stokPaneli = gcnew Panel();
            stokPaneli->Name = L"StokDurumPaneli";

            stokPaneli->Location = Point(30, 265);

            stokPaneli->Size =
                Drawing::Size(1120, 310);

            stokPaneli->BackColor =
                Color::FromArgb(20, 34, 55);

            icerikPaneli->Controls->Add(stokPaneli);

            YaziOlustur(
                stokPaneli,
                L"Stok Durumu",
                20, 15, 18, Color::White, true);

            YaziOlustur(
                stokPaneli,
                L"Mevcut tüp stoklarının genel görünümü",
                22, 52, 10,
                Color::FromArgb(170, 185, 205), false);

            array<int>^ stok = StokVerileriniOku();

            TupKartiOlustur(
                stokPaneli,
                L"2 kg",
                L"Piknik Tüpü",
                stok[0], 20,
                Color::FromArgb(35, 145, 220),
                1);

            TupKartiOlustur(
                stokPaneli,
                L"12 kg",
                L"Ev Tüpü",
                stok[1], 385,
                Color::FromArgb(170, 180, 195),
                2);

            TupKartiOlustur(
                stokPaneli,
                L"45 kg",
                L"Sanayi Tüpü",
                stok[2], 750,
                Color::FromArgb(20, 110, 210),
                3);

            String^ uyari;
            Color uyariRengi;

            if (stok[0] + stok[1] + stok[2] == 0)
            {
                uyari = L"UYARI: Stok bulunmuyor.";
                uyariRengi = Color::FromArgb(255, 110, 100);
            }
            else if (stok[0] <= 5 || stok[1] <= 5 || stok[2] <= 5)
            {
                uyari = L"UYARI: Kritik seviyede tüp stoku bulunmaktadır.";
                uyariRengi = Color::FromArgb(255, 170, 50);
            }
            else
            {
                uyari = L"Stok durumu yeterli.";
                uyariRengi = Color::FromArgb(50, 200, 130);
            }

            YaziOlustur(
                stokPaneli,
                uyari,
                22, 265, 11,
                uyariRengi, true);
        }

        // TUP KARTI OLUSTURMA

        void TupKartiOlustur(
            Panel^ alan,
            String^ kilogram,
            String^ tur,
            int adet,
            int x,
            Color tupRengi,
            int tip)
        {
            Panel^ kart = gcnew Panel();

            kart->Location = Point(x, 85);

            kart->Size = Drawing::Size(345, 165);

            kart->BackColor =
                Color::FromArgb(29, 46, 72);

            alan->Controls->Add(kart);

            // TUP GORSELI

            PictureBox^ resim = gcnew PictureBox();

            resim->Location = Point(12, 10);

            resim->Size = Drawing::Size(105, 115);

            resim->Image = TupResmiOlustur(
                tupRengi, tip);

            resim->SizeMode =
                PictureBoxSizeMode::Zoom;

            kart->Controls->Add(resim);

            // TUP BILGILERI

            YaziOlustur(
                kart, kilogram,
                125, 15, 19, Color::White, true);

            YaziOlustur(
                kart, tur,
                125, 52, 11,
                Color::FromArgb(180, 195, 215), false);

            YaziOlustur(
                kart,
                adet.ToString() + L" adet",
                125, 82, 19, Color::White, true);

            // STOK CUBUGU

            Panel^ cubukArka = gcnew Panel();

            cubukArka->Location = Point(18, 138);

            cubukArka->Size = Drawing::Size(309, 10);

            cubukArka->BackColor =
                Color::FromArgb(65, 80, 100);

            kart->Controls->Add(cubukArka);

            Panel^ cubuk = gcnew Panel();

            cubuk->Dock = DockStyle::Left;

            int oran = Math::Max(
                0, Math::Min(adet, 100));

            cubuk->Width = (309 * oran) / 100;

            if (adet <= 5)
                cubuk->BackColor = Color::Tomato;

            else if (adet <= 15)
                cubuk->BackColor = Color::Orange;

            else
                cubuk->BackColor = Color::LimeGreen;

            cubukArka->Controls->Add(cubuk);
        }

        // TUP GORSELI CIZME FONKSIYONU

        Bitmap^ TupResmiOlustur(
            Color renk,
            int tip)
        {
            Bitmap^ resim = gcnew Bitmap(120, 150);

            Graphics^ g = Graphics::FromImage(resim);

            g->SmoothingMode =
                SmoothingMode::AntiAlias;

            g->Clear(Color::Transparent);

            int x = 30;
            int y = 35;
            int genislik = 60;
            int yukseklik = 95;

            if (tip == 1)
            {
                x = 23;
                y = 65;
                genislik = 74;
                yukseklik = 65;
            }

            if (tip == 3)
            {
                x = 35;
                y = 25;
                genislik = 50;
                yukseklik = 110;
            }

            // GOLGE

            SolidBrush^ golge = gcnew SolidBrush(
                Color::FromArgb(90, 0, 0, 0));

            g->FillEllipse(
                golge, x - 5, 133,
                genislik + 10, 10);

            // TUP GOVDESI

            Rectangle govde = Rectangle(
                x, y, genislik, yukseklik);

            GraphicsPath^ sekil =
                gcnew GraphicsPath();

            int r = 20;

            sekil->AddArc(
                x, y, r, r, 180, 90);

            sekil->AddArc(
                x + genislik - r,
                y, r, r, 270, 90);

            sekil->AddArc(
                x + genislik - r,
                y + yukseklik - r,
                r, r, 0, 90);

            sekil->AddArc(
                x, y + yukseklik - r,
                r, r, 90, 90);

            sekil->CloseFigure();

            LinearGradientBrush^ firca =
                gcnew LinearGradientBrush(
                    govde,
                    ControlPaint::LightLight(renk),
                    ControlPaint::Dark(renk),
                    LinearGradientMode::Horizontal);

            g->FillPath(firca, sekil);

            Pen^ kenar = gcnew Pen(
                ControlPaint::Dark(renk), 2);

            g->DrawPath(kenar, sekil);

            // TUPUN UST KISMI

            SolidBrush^ metal = gcnew SolidBrush(
                Color::FromArgb(170, 185, 200));

            g->FillRectangle(
                metal, 51, y - 12, 18, 13);

            // TUTMA KOLU

            Pen^ kol = gcnew Pen(
                ControlPaint::Light(renk), 5);

            g->DrawRectangle(
                kol, 43, y - 22, 34, 17);

            // ISIK YANSIMASI

            Pen^ isik = gcnew Pen(
                Color::FromArgb(100, 255, 255, 255),
                4);

            g->DrawLine(
                isik,
                x + 10, y + 18,
                x + 10, y + yukseklik - 18);

            // ALT TABAN

            SolidBrush^ taban = gcnew SolidBrush(
                ControlPaint::Dark(renk));

            g->FillRectangle(
                taban,
                x + 8,
                y + yukseklik - 4,
                genislik - 16, 8);

            delete golge;
            delete sekil;
            delete firca;
            delete kenar;
            delete metal;
            delete kol;
            delete isik;
            delete taban;
            delete g;

            return resim;
        }

        // MENU BUTONU

        Button^ MenuButonu(
            String^ metin,
            int y,
            bool aktif)
        {
            Button^ buton = gcnew Button();

            buton->Text = metin;

            buton->Location = Point(15, y);

            buton->Size = Drawing::Size(220, 48);

            buton->Font = gcnew Drawing::Font(
                L"Segoe UI", 11, FontStyle::Bold);

            buton->ForeColor = Color::White;

            buton->BackColor = aktif
                ? Color::FromArgb(255, 122, 24)
                : Color::FromArgb(24, 40, 64);

            buton->FlatStyle = FlatStyle::Flat;

            buton->FlatAppearance->BorderSize = 0;

            buton->FlatAppearance->MouseOverBackColor =
                Color::FromArgb(230, 100, 20);

            buton->Cursor = Cursors::Hand;

            buton->TextAlign =
                ContentAlignment::MiddleLeft;

            buton->Padding =
                System::Windows::Forms::Padding(
                    15, 0, 0, 0);

            solMenu->Controls->Add(buton);

            return buton;
        }

        // CIKIS

        void CikisTiklandi(
            Object^ sender,
            EventArgs^ e)
        {
            this->Close();
        }
    };
}