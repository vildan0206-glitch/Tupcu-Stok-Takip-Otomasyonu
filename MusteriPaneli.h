#pragma once

namespace TupcuOtomasyonu {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::IO;

    public ref class MusteriPaneli : public Panel
    {
    private:

        TextBox^ txtAd;
        TextBox^ txtTelefon;
        TextBox^ txtAdres;
        TextBox^ txtArama;

        DataGridView^ tablo;
        DataTable^ musteriler;
        Label^ toplamMusteri;

        String^ dosyaYolu;
        int sonrakiNo = 1;

    public:

        MusteriPaneli()
        {
            this->Dock = DockStyle::Fill;
            this->AutoScroll = true;
            this->BackColor = Color::FromArgb(11, 21, 38);

            this->Font = gcnew Drawing::Font(
                L"Segoe UI", 10);

            String^ klasor = Path::Combine(
                Environment::GetFolderPath(
                    Environment::SpecialFolder::LocalApplicationData),
                L"TupcuOtomasyonu");

            Directory::CreateDirectory(klasor);

            dosyaYolu = Path::Combine(
                klasor, L"musteriler.xml");

            VerileriHazirla();
            ArayuzOlustur();
            VerileriYukle();
            Listele();
        }

    private:

        // MUSTERI TABLOSU

        void VerileriHazirla()
        {
            musteriler = gcnew DataTable(L"Musteriler");

            musteriler->Columns->Add(
                L"No", Int32::typeid);

            musteriler->Columns->Add(
                L"Ad Soyad", String::typeid);

            musteriler->Columns->Add(
                L"Telefon", String::typeid);

            musteriler->Columns->Add(
                L"Adres", String::typeid);

            musteriler->Columns->Add(
                L"Kayýt Tarihi", String::typeid);
        }

        // ARAYUZ TASARIMI

        void ArayuzOlustur()
        {
            Yazi(this, L"Müþteri Yönetimi",
                30, 20, 26, true);

            Yazi(this,
                L"Müþteri kayýtlarýný ekleyin, düzenleyin ve takip edin.",
                32, 70, 11, false);

            // MUSTERI BILGI PANELI

            Panel^ bilgiPaneli = gcnew Panel();

            bilgiPaneli->Location = Point(30, 115);
            bilgiPaneli->Size = Drawing::Size(350, 570);
            bilgiPaneli->BackColor =
                Color::FromArgb(20, 34, 55);

            this->Controls->Add(bilgiPaneli);

            Yazi(bilgiPaneli,
                L"Müþteri Bilgileri",
                20, 15, 18, true);

            Yazi(bilgiPaneli,
                L"Ad Soyad", 20, 70, 11, false);

            txtAd = Kutu(
                bilgiPaneli, 20, 100, 310);

            Yazi(bilgiPaneli,
                L"Telefon Numarasý",
                20, 145, 11, false);

            txtTelefon = Kutu(
                bilgiPaneli, 20, 175, 310);

            txtTelefon->MaxLength = 20;

            Yazi(bilgiPaneli,
                L"Adres", 20, 220, 11, false);

            txtAdres = Kutu(
                bilgiPaneli, 20, 250, 310);

            txtAdres->Multiline = true;
            txtAdres->Height = 85;

            // ISLEM BUTONLARI

            Button^ ekle = Buton(
                bilgiPaneli, L"MÜÞTERÝ EKLE",
                20, 355, 310,
                Color::FromArgb(255, 122, 24));

            Button^ guncelle = Buton(
                bilgiPaneli, L"GÜNCELLE",
                20, 405, 310,
                Color::FromArgb(30, 115, 190));

            Button^ sil = Buton(
                bilgiPaneli, L"MÜÞTERÝ SÝL",
                20, 455, 310,
                Color::FromArgb(190, 55, 65));

            Button^ temizle = Buton(
                bilgiPaneli, L"TEMÝZLE",
                20, 505, 310,
                Color::FromArgb(65, 80, 105));

            ekle->Click += gcnew EventHandler(
                this, &MusteriPaneli::MusteriEkle);

            guncelle->Click += gcnew EventHandler(
                this, &MusteriPaneli::MusteriGuncelle);

            sil->Click += gcnew EventHandler(
                this, &MusteriPaneli::MusteriSil);

            temizle->Click += gcnew EventHandler(
                this, &MusteriPaneli::TemizleTiklandi);

            // MUSTERI LISTESI PANELI

            Panel^ listePaneli = gcnew Panel();

            listePaneli->Location = Point(400, 115);
            listePaneli->Size = Drawing::Size(750, 570);
            listePaneli->BackColor =
                Color::FromArgb(20, 34, 55);

            this->Controls->Add(listePaneli);

            Yazi(listePaneli,
                L"Müþteri Listesi",
                20, 15, 18, true);

            toplamMusteri = Yazi(
                listePaneli,
                L"Toplam: 0 müþteri",
                20, 55, 11, false);

            txtArama = Kutu(
                listePaneli, 20, 90, 460);

            Button^ ara = Buton(
                listePaneli, L"ARA",
                490, 87, 110,
                Color::FromArgb(255, 122, 24));

            Button^ listele = Buton(
                listePaneli, L"LÝSTELE",
                610, 87, 120,
                Color::FromArgb(30, 115, 190));

            ara->Click += gcnew EventHandler(
                this, &MusteriPaneli::MusteriAra);

            listele->Click += gcnew EventHandler(
                this, &MusteriPaneli::ListeleTiklandi);

            // MUSTERI TABLOSU

            tablo = gcnew DataGridView();

            tablo->Location = Point(20, 145);
            tablo->Size = Drawing::Size(710, 400);

            tablo->BackgroundColor =
                Color::FromArgb(16, 28, 48);

            tablo->BorderStyle =
                System::Windows::Forms::BorderStyle::None;

            tablo->ReadOnly = true;
            tablo->AllowUserToAddRows = false;
            tablo->AllowUserToDeleteRows = false;
            tablo->MultiSelect = false;
            tablo->RowHeadersVisible = false;

            tablo->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;

            tablo->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;

            tablo->EnableHeadersVisualStyles = false;

            tablo->ColumnHeadersDefaultCellStyle->BackColor =
                Color::FromArgb(255, 122, 24);

            tablo->ColumnHeadersDefaultCellStyle->ForeColor =
                Color::White;

            tablo->ColumnHeadersHeight = 40;
            tablo->RowTemplate->Height = 38;

            tablo->DefaultCellStyle->BackColor =
                Color::FromArgb(29, 46, 72);

            tablo->DefaultCellStyle->ForeColor =
                Color::White;

            tablo->DefaultCellStyle->SelectionBackColor =
                Color::FromArgb(35, 105, 160);

            tablo->DefaultCellStyle->SelectionForeColor =
                Color::White;

            tablo->AlternatingRowsDefaultCellStyle->BackColor =
                Color::FromArgb(24, 40, 64);

            listePaneli->Controls->Add(tablo);

            tablo->CellClick +=
                gcnew DataGridViewCellEventHandler(
                    this, &MusteriPaneli::SatirSecildi);
        }

        // YAZI OLUSTURMA

        Label^ Yazi(Control^ alan, String^ metin,
            int x, int y, int punto, bool kalin)
        {
            Label^ label = gcnew Label();

            label->Text = metin;
            label->Location = Point(x, y);
            label->AutoSize = true;
            label->ForeColor = Color::White;

            label->Font = gcnew Drawing::Font(
                L"Segoe UI", punto,
                kalin ? FontStyle::Bold :
                FontStyle::Regular);

            alan->Controls->Add(label);

            return label;
        }

        // METIN KUTUSU OLUSTURMA

        TextBox^ Kutu(Control^ alan,
            int x, int y, int genislik)
        {
            TextBox^ kutu = gcnew TextBox();

            kutu->Location = Point(x, y);
            kutu->Size = Drawing::Size(genislik, 30);

            kutu->BackColor =
                Color::FromArgb(35, 52, 78);

            kutu->ForeColor = Color::White;

            kutu->BorderStyle =
                System::Windows::Forms::BorderStyle::FixedSingle;

            kutu->Font = gcnew Drawing::Font(
                L"Segoe UI", 11);

            alan->Controls->Add(kutu);

            return kutu;
        }

        // BUTON OLUSTURMA

        Button^ Buton(Control^ alan,
            String^ metin, int x, int y,
            int genislik, Color renk)
        {
            Button^ buton = gcnew Button();

            buton->Text = metin;
            buton->Location = Point(x, y);
            buton->Size = Drawing::Size(genislik, 40);

            buton->BackColor = renk;
            buton->ForeColor = Color::White;
            buton->FlatStyle = FlatStyle::Flat;
            buton->FlatAppearance->BorderSize = 0;
            buton->Cursor = Cursors::Hand;

            buton->Font = gcnew Drawing::Font(
                L"Segoe UI", 10, FontStyle::Bold);

            alan->Controls->Add(buton);

            return buton;
        }

        // MUSTERI EKLEME

        void MusteriEkle(Object^ sender, EventArgs^ e)
        {
            if (!BilgilerGecerli())
                return;

            DataRow^ satir = musteriler->NewRow();

            satir[0] = sonrakiNo++;
            satir[1] = txtAd->Text->Trim();
            satir[2] = txtTelefon->Text->Trim();
            satir[3] = txtAdres->Text->Trim();
            satir[4] = DateTime::Now.ToString(L"dd.MM.yyyy");

            musteriler->Rows->Add(satir);

            if (!Kaydet())
            {
                musteriler->Rows->Remove(satir);
                return;
            }

            Listele();
            Temizle();

            MessageBox::Show(
                L"Müþteri baþarýyla eklendi.",
                L"Baþarýlý");
        }

        // MUSTERI ARAMA

        void MusteriAra(Object^ sender, EventArgs^ e)
        {
            String^ aranan = txtArama->Text->Trim();

            DataTable^ sonuc = musteriler->Clone();

            for each (DataRow ^ satir in musteriler->Rows)
            {
                String^ ad = satir[1]->ToString();
                String^ telefon = satir[2]->ToString();

                if (ad->IndexOf(aranan,
                    StringComparison::CurrentCultureIgnoreCase) >= 0
                    || telefon->Contains(aranan))
                {
                    sonuc->ImportRow(satir);
                }
            }

            tablo->DataSource = sonuc;
            tablo->ClearSelection();

            toplamMusteri->Text =
                L"Bulunan: " +
                sonuc->Rows->Count.ToString() +
                L" müþteri";
        }

        // MUSTERI LISTELEME

        void Listele()
        {
            tablo->DataSource = musteriler;
            tablo->ClearSelection();

            toplamMusteri->Text =
                L"Toplam: " +
                musteriler->Rows->Count.ToString() +
                L" müþteri";
        }

        void ListeleTiklandi(
            Object^ sender, EventArgs^ e)
        {
            txtArama->Clear();
            Listele();
        }

        // SECILEN MUSTERIYI BULMA

        DataRow^ SeciliMusteri()
        {
            if (tablo->SelectedRows->Count == 0)
                return nullptr;

            int no = Convert::ToInt32(
                tablo->SelectedRows[0]->Cells[0]->Value);

            for each (DataRow ^ satir in musteriler->Rows)
            {
                if (Convert::ToInt32(satir[0]) == no)
                    return satir;
            }

            return nullptr;
        }

        // TABLODAN MUSTERI SECME

        void SatirSecildi(
            Object^ sender,
            DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0)
                return;

            DataRow^ satir = SeciliMusteri();

            if (satir == nullptr)
                return;

            txtAd->Text = satir[1]->ToString();
            txtTelefon->Text = satir[2]->ToString();
            txtAdres->Text = satir[3]->ToString();
        }

        // MUSTERI GUNCELLEME

        void MusteriGuncelle(
            Object^ sender, EventArgs^ e)
        {
            DataRow^ satir = SeciliMusteri();

            if (satir == nullptr)
            {
                MessageBox::Show(
                    L"Lütfen bir müþteri seçiniz.");
                return;
            }

            if (!BilgilerGecerli())
                return;

            array<Object^>^ eski = satir->ItemArray;

            satir[1] = txtAd->Text->Trim();
            satir[2] = txtTelefon->Text->Trim();
            satir[3] = txtAdres->Text->Trim();

            if (!Kaydet())
            {
                satir->ItemArray = eski;
                return;
            }

            Listele();
            Temizle();

            MessageBox::Show(
                L"Müþteri bilgileri güncellendi.");
        }

        // MUSTERI SILME

        void MusteriSil(
            Object^ sender, EventArgs^ e)
        {
            DataRow^ satir = SeciliMusteri();

            if (satir == nullptr)
            {
                MessageBox::Show(
                    L"Lütfen silinecek müþteriyi seçiniz.");
                return;
            }

            if (MessageBox::Show(
                L"Bu müþteriyi silmek istiyor musunuz?",
                L"Silme Onayý",
                MessageBoxButtons::YesNo,
                MessageBoxIcon::Question)
                == System::Windows::Forms::DialogResult::Yes)
            {
                int sira = musteriler->Rows->IndexOf(satir);
                array<Object^>^ eski = satir->ItemArray;

                musteriler->Rows->Remove(satir);

                if (!Kaydet())
                {
                    DataRow^ geri = musteriler->NewRow();
                    geri->ItemArray = eski;
                    musteriler->Rows->InsertAt(geri, sira);
                    Listele();
                    return;
                }

                Listele();
                Temizle();

                MessageBox::Show(
                    L"Müþteri baþarýyla silindi.");
            }
        }

        // BILGI KONTROLU

        bool BilgilerGecerli()
        {
            if (String::IsNullOrWhiteSpace(txtAd->Text)
                || String::IsNullOrWhiteSpace(txtTelefon->Text)
                || String::IsNullOrWhiteSpace(txtAdres->Text))
            {
                MessageBox::Show(
                    L"Lütfen bütün alanlarý doldurunuz.");

                return false;
            }

            return true;
        }

        // KUTULARI TEMIZLEME

        void Temizle()
        {
            txtAd->Clear();
            txtTelefon->Clear();
            txtAdres->Clear();
            tablo->ClearSelection();
            txtAd->Focus();
        }

        void TemizleTiklandi(
            Object^ sender, EventArgs^ e)
        {
            Temizle();
        }

        // KALICI DOSYA KAYDI

        bool Kaydet()
        {
            try
            {
                musteriler->WriteXml(
                    dosyaYolu, XmlWriteMode::WriteSchema);

                return true;
            }
            catch (Exception^ hata)
            {
                MessageBox::Show(
                    L"Kayýt hatasý: " + hata->Message);

                return false;
            }
        }

        // KAYITLI MUSTERILERI YUKLEME

        void VerileriYukle()
        {
            if (!File::Exists(dosyaYolu))
                return;

            try
            {
                DataTable^ yuklenen =
                    gcnew DataTable(L"Musteriler");

                yuklenen->ReadXml(dosyaYolu);

                for each (DataRow ^ satir in yuklenen->Rows)
                {
                    musteriler->ImportRow(satir);

                    int no = Convert::ToInt32(satir[0]);

                    if (no >= sonrakiNo)
                        sonrakiNo = no + 1;
                }
            }
            catch (Exception^ hata)
            {
                MessageBox::Show(
                    L"Dosya okuma hatasý: " +
                    hata->Message);
            }
        }
    };
}